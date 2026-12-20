/*
 * Qt 2 QLineEdit text placement for Qt 6 line edits.
 *
 * Qt 2's QLineEdit drew its text itself (paintEvent/updateOffset): the baseline at
 * (inner height + fm.height()) / 2 - fm.descent() - 1 of the area inside the frame, the text
 * and cursor 2 pixels from the left and right edges. Qt 6 centres the line box
 * ((height - fm.height() + 1) / 2) and keeps 2 more pixels on the right (cursor, bearing).
 *
 * setQt2TextPlacement() gives a line edit text margins that move Qt 6's text to the Qt 2
 * position, kept up to date on resize and font changes (an event filter on the widget).
 * The device fonts carry descent + 1 (scripts/convert-fonts.py), so Qt 6's fm.height() is
 * Qt 2's and Qt 2's descent is fm.descent() - 1.
 *
 * The selection is also filled over Qt 2's height (fm.height() + 2 rows).
 *
 * (A QStyle::SE_LineEditContents override would cover every line edit, but the application
 * style sheet's QStyleSheetStyle answers that sub-element itself.)
 */
#ifndef NOAH_QT2LINEEDIT_H
#define NOAH_QT2LINEEDIT_H

class QLineEdit;

namespace Noah {

void setQt2TextPlacement(QLineEdit *edit);

} // namespace Noah

#endif
