/*
 * nmtreattype.h -- the change kind carried by the file-change signals of the rmanager file
 * views (the vendor's E_TreatType).
 */
#ifndef RMANAGER_NMTREATTYPE_H
#define RMANAGER_NMTREATTYPE_H

enum E_TreatType {
    TreatCut = 1,   // the first selected item is cut
    TreatCopy = 2   // the first selected item is copied
};

#endif // RMANAGER_NMTREATTYPE_H
