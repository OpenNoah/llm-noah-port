/*
 * NMFileSearch -- see nmfilesearch.h. Fixed geometry (the vendor's): line edit
 * (18,32,218,24), OK button (240,30,60,28), prompt "Input:" painted at (18,26).
 */
#include "nmfilesearch.h"
#include "nmmessagebox.h"

#include "nmresultview.h"
#include "nmsearchresult.h"
#include "noahpaths.h"
#include "qt2lineedit.h"
#include "noahtheme.h"

#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QRegularExpression>

NMFileSearch::NMFileSearch(QWidget *parent)
    : NMQDialog(parent, false)
{
    setObjectName(QStringLiteral("FileSearch"));
    // WStyle_ContextHelp and qt_vendor_reserved (Close = "back to the previous window").
    setContextHelp(true);
    setCloseIsBack(true);
    setWindowTitle(tr("Search"));
    setClientSize(320, 168);

    m_pLineEdit = new QLineEdit(client());
    m_pLineEdit->setFrame(false);
    Noah::setQt2TextPlacement(m_pLineEdit);   // Qt 2 QLineEdit text position
    m_pLineEdit->setGeometry(18, 32, 218, 24);
    connect(m_pLineEdit, &QLineEdit::returnPressed, this, &NMFileSearch::showResult);

    m_pOkButton = new QPushButton(tr("OK"), client());
    m_pOkButton->setGeometry(240, 30, 60, 28);
    connect(m_pOkButton, &QPushButton::clicked, this, &NMFileSearch::showResult);

    setBackgroundPixmap(QPixmap(Noah::picPath(QStringLiteral("np1000/systemsettings/search_bg.png"))));
}

NMFileSearch::~NMFileSearch() = default;

void NMFileSearch::setText(const QString &text)
{
    m_pLineEdit->setText(text);
}

void NMFileSearch::search(const QString &keyword)
{
    // The vendor ran find <dir> -name "*<keyword>*" with the quotes dropped from the keyword
    // and each letter turned into a [Xx] class (so the glob ignores case), and skipped the
    // storage roots in the output; the port walks the directory the same way (find lists
    // hidden entries and symbolic links, without following them).
    QString kw = keyword;
    kw.remove(QLatin1Char('"'));
    const QRegularExpression re(
        QRegularExpression::wildcardToRegularExpression(
            QStringLiteral("*") + kw + QStringLiteral("*"),
            QRegularExpression::NonPathWildcardConversion),
        QRegularExpression::CaseInsensitiveOption);
    QDirIterator it(m_searchDir, QDir::AllEntries | QDir::Hidden | QDir::System | QDir::NoDotAndDotDot,
                    QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        const QString path = it.filePath();
        if (!re.match(it.fileName()).hasMatch())
            continue;
        if (!m_found)
            m_found = true;
        m_pResult->insertItem(path);
    }
}

void NMFileSearch::showResult()
{
    if (!m_pResult) {
        m_pResult = new NMSearchResult;
        connect(m_pResult, &NMSearchResult::fileChanged, this, &NMFileSearch::fileChanged);
        connect(m_pResult, &NMSearchResult::clickDirItem, this, &NMFileSearch::entryDir);
        connect(m_pResult, &NMSearchResult::clickDirItem, this, &QDialog::accept);
    } else {
        m_pResult->clear();
    }
    m_found = false;

    search(m_pLineEdit->text());

    if (!m_found) {
        NMMessageBox mb(QString::fromUtf8("\xe6\x90\x9c\xe7\xb4\xa2\xe5\xae\x8c\xe6\xaf\x95"),   // 搜索完毕
                        QString::fromUtf8("\xe6\xb2\xa1\xe6\x9c\x89\xe6\x89\xbe\xe5\x88\xb0\xe7\x9b\xb8"
                                            "\xe5\xba\x94\xe7\x9a\x84\xe6\x96\x87\xe4\xbb\xb6!"),   // 没有找到相应的文件!
                        NMMessageBox::Warning, NMMessageBox::Ok, 0, 0, this, true);
        mb.setButtonText(NMMessageBox::Ok, QString::fromUtf8("\xe7\xa1\xae\xe5\xae\x9a"));   // 确定
        mb.exec();
    } else {
        m_pResult->showQpeMaximized();    // vendor: showMaximized()
        hide();
        m_pResult->selectedFirstItem();
    }
}

void NMFileSearch::closeEvent(QCloseEvent *e)
{
    reject();
    emit lostFocus();
    QDialog::closeEvent(e);
}

void NMFileSearch::paintClient(QPainter &p)
{
    // The vendor paintEvent: drawText(18, 26, tr("Input:")) on the dialog (= client area).
    p.drawText(18, 26, tr("Input:"));
}
