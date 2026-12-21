/* VLStorage and the disk helpers. Reconstructed from the vendor VLE (TU
 * 0x4637F0..0x4661AC); see vlstorage.h and np1501 notes 16 §59.
 * Checked against the disassembly only. */

#include "vlstorage.h"
#include <QFileInfo>
#include <QByteArray>
#include "qt2compat.h"
#include <QStorageInfo>
#include <QTextStream>
#include <QBuffer>
#include <stdint.h>
#include <unistd.h>
#include "vlcrypt.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>        /* sync */
#include <stdlib.h>        /* getenv */
#include <qstringlist.h>
#include <qfile.h>
#include <qtextstream.h>
#include <qtextcodec.h>
#include <qimage.h>
#include <qvaluelist.h>

const char* VL_ERROR_MSG[17] = {
    "\xd5\xfd\xb3\xa3",                         /* 正常 */
    "\xb2\xce\xca\xfd\xb4\xed\xce\xf3",         /* 参数错误 */
    "\xce\xb4\xc9\xe8\xd6\xc3\xca\xb5\xd1\xe9\xce\xc4\xbc\xfe\xb1\xea\xd6\xbe", /* 未设置实验文件标志 */
    "\xb4\xf2\xbf\xaa\xce\xc4\xbc\xfe\xca\xa7\xb0\xdc", /* 打开文件失败 */
    "\xc2\xb7\xbe\xb6\xb2\xbb\xb4\xe6\xd4\xda\xbb\xf2\xce\xc4\xbc\xfe\xc3\xfb\xb2\xbb\xba\xcf\xb7\xa8"
        "\xa3\xac\xb4\xb4\xbd\xa8\xce\xc4\xbc\xfe\xca\xa7\xb0\xdc", /* 路径不存在或文件名不合法，创建文件失败 */
    "\xce\xc4\xbc\xfe\xb2\xd9\xd7\xf7\xca\xa7\xb0\xdc", /* 文件操作失败 */
    "\xb4\xc5\xc5\xcc\xbf\xd5\xbc\xe4\xb2\xbb\xd7\xe3", /* 磁盘空间不足 */
    "\xbd\xbb\xbb\xbb\xc7\xf8\xbf\xd5\xbc\xe4\xb2\xbb\xd7\xe3", /* 交换区空间不足 */
    "\xce\xc4\xbc\xfe\xb8\xf1\xca\xbd\xb4\xed\xce\xf3", /* 文件格式错误 */
    "\xca\xfd\xbe\xdd\xb4\xa6\xc0\xed\xb3\xf6\xb4\xed", /* 数据处理出错 */
    "\xca\xfd\xbe\xdd\xb4\xa6\xc0\xed\xb3\xf6\xb4\xed", /* 数据处理出错 */
    "\xce\xc4\xbc\xfe\xb0\xe6\xb1\xbe\xb9\xfd\xb8\xdf\xa3\xac\xd0\xe8\xd2\xaa\xc9\xfd\xbc\xb6\xb3\xcc\xd0\xf2", /* 文件版本过高，需要升级程序 */
    "\xbc\xd3\xc3\xdc\xbf\xe2\xb0\xe6\xb1\xbe\xb9\xfd\xb8\xdf\xa3\xac\xd0\xe8\xd2\xaa\xc9\xfd\xbc\xb6\xb3\xcc\xd0\xf2", /* 加密库版本过高，需要升级程序 */
    "\xce\xc4\xbc\xfe\xd0\xa3\xd1\xe9\xb4\xed\xce\xf3", /* 文件校验错误 */
    "\xc3\xbb\xd3\xd0\xca\xfd\xbe\xdd",         /* 没有数据 */
    "\xce\xb4\xd6\xaa\xb4\xed\xce\xf3"          /* 未知错误 */
};

VLStorage::VLStorage()
{
    m_magic[0] = 'N';
    m_magic[1] = 'O';
    m_magic[2] = 'A';
    m_magic[3] = 'H';
    m_magic[4] = 'V';
    m_magic[5] = 'L';
    m_version = 5;
    m_b7 = 1;
    m_b8 = 0;
    m_encrypted = 0;
    m_encVersion = 1;
    m_b11 = 0;
    memset(m_author, 0, sizeof(m_author));
    m_offset[0] = -1;
    m_offset[1] = -1;
    m_offset[2] = -1;
    m_offset[3] = -1;
    m_key = 0xff;
    m_end = 0;
    memset(m_reserved, 0xff, sizeof(m_reserved));
    m_res.data = 0;
    m_res.size = 0;
    m_res.owned = false;
    m_data.data = 0;
    m_data.size = 0;
    m_data.owned = false;
    m_info.data = 0;
    m_info.size = 0;
    m_info.owned = false;
    m_error = 0;
}

void VLStorage::delVLData(tagVLData* d)
{
    if (d->data && d->owned)
        delete[] d->data;
    d->data = 0;
    d->size = 0;
    d->owned = false;
}

void VLStorage::newVLData(tagVLData* d, int32_t size)
{
    delVLData(d);
    d->data = new uchar[size];
    d->size = size;
    memset(d->data, 0, size);
    d->owned = true;
}

VLStorage::~VLStorage()
{
    delVLData(&m_data);
    delVLData(&m_info);
    delVLData(&m_res);
}

int VLStorage::setGeneralData(tagVLData* d, uchar* buf, int32_t size)
{
    if (d->data && d->owned) {
        delete[] d->data;
        d->data = 0;
        d->size = 0;
        d->owned = false;
    }
    d->data = buf;
    d->size = size;
    d->owned = false;
    m_error = 0;
    return 0;
}

int VLStorage::setInfoData(uchar* buf, int32_t size)
{
    return setGeneralData(&m_info, buf, size);
}

int VLStorage::setDataData(uchar* buf, int32_t size)
{
    return setGeneralData(&m_data, buf, size);
}

int VLStorage::setResData(uchar* buf, int32_t size)
{
    return setGeneralData(&m_res, buf, size);
}

int VLStorage::outputVLData(tagVLData* d, const char* path)
{
    if (!path) {
        m_error = 1;
        return 1;
    }
    if (!d->data) {
        m_error = 14;
        return 14;
    }
    m_error = 15;
    FILE* f = fopen(path, "wb");
    if (!f) {
        m_error = 4;
        return 4;
    }
    fwrite(d->data, 1, d->size, f);
    fclose(f);
    sync();
    m_error = 0;
    return 0;
}

int VLStorage::outputInfo(const char* path)
{
    return outputVLData(&m_info, path);
}

int VLStorage::outputData(const char* path)
{
    return outputVLData(&m_data, path);
}

int VLStorage::outputRes(const char* path)
{
    return outputVLData(&m_res, path);
}

int VLStorage::setGeneralURL(tagVLData* d, const char* path)
{
    if (!path) {
        m_error = 1;
        return 1;
    }
    m_error = 15;
    FILE* f = fopen(path, "rb");
    if (!f) {
        m_error = 3;
        return 3;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        m_error = 5;
        return 5;
    }
    newVLData(d, ftell(f));
    fseek(f, 0, SEEK_SET);
    fread(d->data, 1, d->size, f);
    fclose(f);
    m_error = 0;
    return 0;
}

int VLStorage::setInfoURL(const char* path)
{
    return setGeneralURL(&m_info, path);
}

int VLStorage::setDataURL(const char* path)
{
    return setGeneralURL(&m_data, path);
}

int VLStorage::setResURL(const char* path)
{
    return setGeneralURL(&m_res, path);
}

/* Reads the header and the three blobs, then unscrambles the data
 * blob. An encrypted file with an empty data blob returns 15 (vendor
 * quirk kept). */
int VLStorage::open(const char* path)
{
    if (!path) {
        m_error = 1;
        return 1;
    }
    m_error = 15;
    FILE* f = fopen(path, "rb");
    if (!f) {
        m_error = 3;
        return 3;
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        m_error = 5;
        return 5;
    }
    if (ftell(f) <= 64) {
        fclose(f);
        m_error = 8;
        return 8;
    }
    fseek(f, 0, SEEK_SET);
    fread(this, 64, 1, f);
    if (*(int32_t*)m_magic != 0x48414f4e || *(unsigned short*)(m_magic + 4) != 0x4c56
        || m_version > 4) {
        fclose(f);
        m_error = 8;
        return 8;
    }
    if (m_b7 > 1) {
        fclose(f);
        m_error = 11;
        return 11;
    }
    int32_t size = m_offset[1] - m_offset[0];
    if (m_offset[0] != -1 && size > 0) {
        newVLData(&m_info, size);
        fseek(f, m_offset[0] + 64, SEEK_SET);
        fread(m_info.data, 1, size, f);
    } else
        delVLData(&m_info);
    size = m_offset[2] - m_offset[1];
    if (m_offset[1] != -1 && size > 0) {
        newVLData(&m_data, size);
        fseek(f, m_offset[1] + 64, SEEK_SET);
        fread(m_data.data, 1, size, f);
    } else
        delVLData(&m_data);
    size = m_end - m_offset[2];
    if (m_offset[2] != -1 && size > 0) {
        newVLData(&m_res, size);
        fseek(f, m_offset[2] + 64, SEEK_SET);
        fread(m_res.data, 1, size, f);
    } else
        delVLData(&m_res);
    fclose(f);
    if (m_encrypted == 1) {
        if (m_encVersion > 1) {
            m_error = 11;
            goto out;
        }
        if (!m_data.data)
            goto out;
        if (!vlDerypt(m_data.data, m_data.size, m_key)) {
            m_error = 10;
            goto out;
        }
    }
    m_error = 0;
out:
    return m_error;
}

int isExistsSDCard()
{
    return 0;      /* no SD card slot on the host */
}

qint64 GetDiskFreeSize(const char* path)
{
    QStorageInfo info(QString::fromLocal8Bit(path));
    return info.isValid() ? info.bytesAvailable() : -1;
}

bool CheckDiskFree(const char* path)
{
    qint64 n = GetDiskFreeSize(path);
    if (n == -1)
        return false;
    if (n < 1024 * 1024)
        return false;
    return true;
}

/* Writes the header and the three blobs. The data blob is scrambled in
 * place first. On an encryption failure the file is left open (vendor
 * quirk kept). The version byte is checked but not written, so a fresh
 * VLStorage (version 5) cannot save. */
int VLStorage::save(const char* path)
{
    if (!path) {
        m_error = 1;
        return 1;
    }
    if (m_version >= 5) {
        m_error = 2;
        return 2;
    }
    // The vendor measured the free space of /mnt/UsrDisk or /mnt/mmc; the port measures the
    // folder the file goes to (the file itself need not exist yet).
    const char* disk;
    QByteArray dir;
    if (strncmp(path, "/mnt/UsrDisk", 12) == 0)
        disk = "/mnt/UsrDisk";
    else if (strncmp(path, "/mnt/mmc", 8) == 0)
        disk = "/mnt/mmc";
    else {
        dir = QFileInfo(QString::fromLocal8Bit(path)).absolutePath().toLocal8Bit();
        disk = dir.constData();
    }
    if (!CheckDiskFree(disk)) {
        m_error = 6;
        return 6;
    }
    m_error = 15;
    FILE* f = fopen(path, "wb");
    if (!f) {
        m_error = 4;
        return 4;
    }
    m_magic[0] = 'N';
    m_magic[1] = 'O';
    m_magic[2] = 'A';
    m_magic[3] = 'H';
    m_magic[4] = 'V';
    m_magic[5] = 'L';
    m_b7 = 1;
    m_b8 = 0;
    if (m_data.data) {
        m_key = vlEncrypt(m_data.data, m_data.size);
        if (!m_key) {
            m_error = 9;
            return 9;
        }
        m_encrypted = 1;
    } else {
        m_key = 0xff;
        m_encrypted = 0;
    }
    m_encVersion = 1;
    m_b11 = 0;
    strcpy(m_author, "Carl Van");
    m_offset[0] = 0;
    m_offset[1] = m_info.size;
    m_offset[2] = m_info.size + m_data.size;
    m_offset[3] = -1;
    m_end = m_offset[2] + m_res.size;
    memset(m_reserved, 0xff, sizeof(m_reserved));
    fwrite(this, 64, 1, f);
    if (m_info.data)
        fwrite(m_info.data, 1, m_info.size, f);
    if (m_data.data)
        fwrite(m_data.data, 1, m_data.size, f);
    if (m_res.data)
        fwrite(m_res.data, 1, m_res.size, f);
    fclose(f);
    sync();
    m_error = 0;
    return 0;
}

/* Writes each string GBK-encoded with a '\n' appended. The vendor
 * looks the codec up once per line. Callers ignore the result, so it is
 * void here (the mangled name does not record it). */
void saveDataToFile(const QString& path, QStringList& list)
{
    QFile f(path);
    if (f.open(QIODevice::WriteOnly)) {
        char buf[1024];
        memset(buf, 0, sizeof(buf));
        for (uint i = 0; i < list.count(); i++) {
            strcpy(buf, QTextCodec::codecForName("GBK")->fromUnicode(list[i]));
            strcat(buf, "\n");
            f.write(buf, qint64(strlen(buf)));
        }
        f.close();
        sync();
    } else
        qWarning(".............Open file %s for write failed!", path.toLatin1().constData());
}

/* The two image-list helpers at 0x464CB4 and 0x465310 have no GOT
 * entry (uncalled), so the vendor has no names for them; ours are
 * readImageList and saveImageList. Format: a uint count, then for each
 * image a int32_t size and that many bytes of PNG. */
void readImageList(const char* path, QValueList<QImage>& list)
{
    if (!path)
        return;
    FILE* f = fopen(path, "rb");
    unsigned int count = 0;
    unsigned int size = 0;
    QImage img;
    if (!f) {
        printf("open file %s for read failed!\n", path);
        return;
    }
    {
        fread(&count, 4, 1, f);
        list.clear();
        for (unsigned int i = 0; i < count; i++) {
            size = 0;
            fread(&size, 4, 1, f);
            uchar* buf = (uchar*)malloc(size);
            if (!buf)
                break;
            fread(buf, size, 1, f);
            img.loadFromData(buf, size, "PNG");
            list.append(img);
            free(buf);
        }
        fclose(f);
    }
}

/* Each image goes through /tmp/tmpimg.png (saved as PNG, read back).
 * When malloc fails the temporary FILE is left open (vendor quirk
 * kept). */
void saveImageList(const char* path, QValueList<QImage>& list)
{
    if (!path)
        return;
    uint32_t count = 0;
    FILE* f = fopen(path, "wb");
    if (!f) {
        printf("open file %s for write failed!\n", path);
        return;
    }
    count = list.count();
    fwrite(&count, 4, 1, f);
    for (unsigned int i = 0; i < count; i++) {
        QByteArray png;
        QBuffer buffer(&png);
        buffer.open(QIODevice::WriteOnly);
        list[i].save(&buffer, "PNG");
        int32_t size = int32_t(png.size());
        fwrite(&size, 4, 1, f);
        fwrite(png.constData(), size, 1, f);
    }
    fclose(f);
}

/* Replaces list with the file's lines (GBK text, as the device writes them). */
void readDataFromFile(const QString& path, QStringList& list)
{
    list.clear();
    QFile f(path);
    if (f.open(QIODevice::ReadOnly)) {
        const QByteArray all = f.readAll();
        f.close();
        const QList<QByteArray> lines = all.split('\n');
        for (int i = 0; i < lines.size(); i++) {
            if (i == lines.size() - 1 && lines[i].isEmpty())
                break;
            QByteArray l = lines[i];
            if (l.endsWith('\r'))
                l.chop(1);
            list.append(Noah::fromGbk(l.constData(), int(l.size())));
        }
    } else
        qWarning(".............Open file %s for read failed!", path.toLatin1().constData());
}
