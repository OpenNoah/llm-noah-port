/*
 * vlmath.h — the vendor's math library (vlmath.cpp, vendor
 * ../vlpublic/vlmath.cpp). All are GLOBAL free functions.
 */
#ifndef VLMATH_H
#define VLMATH_H

extern int x_sign;
double vlsin(double x);
double vlcos(double x);
double vlasin2(double x);
double vlsqrt(double x);
double vlasin(double x);
double xy_to_rad(double x, double y);
double vlatan2(double x);
double vlatan(double x);
int vlround(double x);
int random(int n);
double vltan2(double x);
double vltan(double x);

#endif /* VLMATH_H */
