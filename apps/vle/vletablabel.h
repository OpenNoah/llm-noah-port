#ifndef VLETABLABEL_H
#define VLETABLABEL_H

/* vleTabLabel: a fixed-size QLabel that emits labelPlace(id) when it is
 * released (vendor TU 0x46BBA0..0x46CAC0 plus its moc code at
 * 0x5B58F0). The id is stored at +228, right after QLabel. The same TU
 * holds changeBlName. Notes 16 §57. */

#include <qlabel.h>

class vleTabLabel : public QLabel
{
    Q_OBJECT
public:
    vleTabLabel(int w, int h, int id, QWidget* parent = 0, char* name = 0);
    ~vleTabLabel();

signals:
    void labelPlace(int);

protected:
    void mouseReleaseEvent(QMouseEvent*);

private:
    int m_id;   /* +228 */
};

/* Rename the variable prefix `oldName` to `newName` in every myallbl
 * entry: in field +40 and in the text when followed by ' ', and in the
 * name when followed by '.'. */
void changeBlName(QString oldName, QString newName);

#endif /* VLETABLABEL_H */
