/*
 * Placeholders for the dialogs that are not ported yet. Each has the constructor and
 * result calls the canvas uses; exec() only logs. Replaced by the real classes (the
 * vle*.h headers) as each dialog is ported.
 */
#ifndef VLE_DIALOGS_PENDING_H
#define VLE_DIALOGS_PENDING_H
#include "qt2compat.h"
#include <QDialog>

enum YIBIAO_TYPE {
    YB_ANPEIBIAO = 0,           /* 安培表, 06_3adlb */
    YB_FUTEBIAO,                /* 伏特表, 3_15vdyb */
    YB_LINGMINDIANLIUJI,        /* 灵敏电流计, lingmindianniuji */
    YB_WEIANBIAO,               /* 微安表, haoanbiao */
    YB_SHUZI_ANPEIBIAO,         /* 数字安培表, dianniubiao */
    YB_SHUZI_FUTEBIAO,          /* 数字伏特表, dianyabiao */
    YB_SHUZI_OUMUBIAO           /* 数字欧姆表 (caption only; no pictures) */
};
enum FADIANJI_TYPE {
    JIAOLIU_FADIANJI = 0,   /* 交流 (AC) */
    ZHILIU_FADIANJI = 1     /* 直流 (DC) */
};
enum DIANZU_TYPE {
    DZ_PUTONG = 0,      /* 普通电阻 */
    DZ_HUADONG,         /* 滑动变阻器 */
    DZ_SI,              /* 电阻丝 */
    DZ_XIANG            /* 变阻箱 */
};
enum CELLTYPE {
    CELL_GAN_1V5 = 0,       /* 1.5V 干电池 */
    CELL_XU,                /* 蓄电池 (2 V) */
    CELL_9V,                /* 9V 电池 */
    CELL_WUXIAN,            /* 无限电源 (the voltage is editable) */
    CELL_GAN_GROUP,         /* 干电池组 (1.5 V per cell) */
    CELL_XU_GROUP           /* 蓄电池组 (2 V per cell) */
};
enum OUT_TYPE {
    OUT_DIANDENG = 0,       /* 电灯参数设置 */
    OUT_XINHAODENG,         /* 信号灯参数设置 */
    OUT_DIANLING            /* 电铃参数设置 */
};

#define VLE_PENDING_DIALOG(NAME) \
    class NAME : public QDialog { public: \
        NAME(QWidget *parent = nullptr) : QDialog(parent) {} \
        int exec() override { qWarning("VLE: " #NAME " is not ported yet"); return QDialog::Rejected; } \
        int getType() { return 0; } \
        void createData() {} void saveData() {} };
class vleBaoXianSi : public QDialog { public: vleBaoXianSi(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleJiDianQi : public QDialog { public: vleJiDianQi(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleXianQuanCiTie : public QDialog { public: vleXianQuanCiTie(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleQieGeCiLiXian : public QDialog { public: vleQieGeCiLiXian(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleFaDianJi : public QDialog { public: vleFaDianJi(FADIANJI_TYPE, QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleNoteEdit : public QDialog { public: vleNoteEdit(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } void createData() {} void saveData() {} };
class vleInputPassword : public QDialog { public: vleInputPassword(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleHeiHeZi : public QDialog { public: vleHeiHeZi(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleYiBiaoPan : public QDialog { public: vleYiBiaoPan(YIBIAO_TYPE, QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } int getType() { return 0; } };
class vleBulbChoice : public QDialog { public: vleBulbChoice(QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleCellSet : public QDialog { public: vleCellSet(CELLTYPE, QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleDianZu : public QDialog { public: vleDianZu(DIANZU_TYPE, QWidget *p = nullptr, const char * = nullptr, unsigned = 0) : QDialog(p) {} int exec() override { return 0; } };
class vleYiBiao : public QDialog { public: vleYiBiao(YIBIAO_TYPE, QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class vleOutWin : public QDialog { public: vleOutWin(OUT_TYPE, QWidget *p = nullptr, const char * = nullptr) : QDialog(p) {} int exec() override { return 0; } };
class VLEProgramWnd { public: static int error(int, int, QWidget *) { return 0; } static int edit(int, QWidget *) { return 0; } };
#endif
