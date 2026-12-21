/*
 * vlmath.cpp — the vendor's hand-written math library.
 *
 * The vendor compiled this as "../vlpublic/vlmath.cpp" (the string
 * vltan2's error printf passes for __FILE__). Its functions sit at
 * 0x4608b0..0x462c9c, in this order: vlsin, vlcos, vlasin2, vlsqrt,
 * vlasin, xy_to_rad, vlatan2, vlatan, an unnamed rounding helper (see
 * vlround), random and vltan2/vltan (np1501 notes 16 §49).
 *
 * Every function is a piecewise degree-7 polynomial fit or a wrapper
 * around one. The constants, comparison thresholds and operation order
 * are the vendor's: each polynomial is evaluated in Horner form as
 * written. Results differ from libm in the low bits, and some
 * arguments fall outside every interval: those return 0.0, or an
 * uninitialised value in vlasin2's case. See the comment on each
 * function.
 *
 * x_sign is a global shared by vlasin, vlatan, vltan and vltan2: the
 * wrapper records the argument's sign there and vltan2 flips it while
 * folding quadrants.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "vlmath.h"

int x_sign;   /* 0x647ae0 (.bss, GLOBAL) */

double vlsin(double x)
{
    /* @0x4608b0 (1412 B): reduce x into [0, 2pi], fold it into
     * [0, pi/2] with a sign, then evaluate one of five fits. Above 1.6
     * (unreachable after folding) the result is 0.0. */
    double r;
    int sign;
    while (x < 0.0 || x > 6.283185307179586) {
        if (x < 0.0)
            x += 6.283185307179586;
        else
            x -= 6.283185307179586;
    }
    sign = 1;
    if (x <= 1.5707963267948966) {
        /* first quadrant: as is */
    } else if (x <= 3.141592653589793) {
        x = 3.141592653589793 - x;
        sign = 1;
    } else if (x <= 4.71238898038469) {
        x = x - 3.141592653589793;
        sign = -1;
    } else if (x <= 6.283185307179586) {
        x = 6.283185307179586 - x;
        sign = -1;
    }
    if (x < 1e-06) {
        r = x;
    } else if (x < 0.1) {
        r = x * -0.00019796317661324532;
        r = r - 1.257042263429044e-07;
        r = x * r; r = r + 0.008333348717189005;
        r = x * r; r = r - 9.87703437790198e-10;
        r = x * r; r = r - 0.16666666663295185;
        r = x * r; r = r - 5.629006270251763e-13;
        r = x * r; r = r + 1.0000000000000036;
        r = x * r; r = r - 3.686499144687529e-18;
    } else if (x < 0.5) {
        r = x * -0.0001892877874286383;
        r = r - 1.235450189998852e-05;
        r = x * r; r = r + 0.008341120488460228;
        r = x * r; r = r - 2.797891837022547e-06;
        r = x * r; r = r - 0.16666606452258045;
        r = x * r; r = r - 7.638580367536063e-08;
        r = x * r; r = r + 1.0000000052345175;
        r = x * r; r = r - 1.485220002539478e-10;
    } else if (x < 0.9) {
        r = x * -0.00015154375611294165;
        r = r - 0.0001509050011065013;
        r = x * r; r = r + 0.008566863989451466;
        r = x * r; r = r - 0.00021321770479140398;
        r = x * r; r = r - 0.16654561550096067;
        r = x * r; r = r - 4.218074081127621e-05;
        r = x * r; r = r + 1.000008288000094;
        r = x * r; r = r - 7.048402242970653e-07;
    } else if (x < 1.3) {
        r = x * -8.987424263397448e-05;
        r = r - 0.0005439891899069344;
        r = x * r; r = r + 0.009653996584267487;
        r = x * r; r = r - 0.0019031899895190973;
        r = x * r; r = r - 0.1649522132438052;
        r = x * r; r = r - 0.0009524818948184466;
        r = x * r; r = r + 1.0002997412815655;
        r = x * r; r = r - 4.100449703581255e-05;
    } else if (x <= 1.6) {
        r = x * -2.3890893454892478e-05;
        r = r - 0.001135167753821895;
        r = x * r; r = r + 0.01193499153551111;
        r = x * r; r = r - 0.006816106755755431;
        r = x * r; r = r - 0.1585732123388423;
        r = x * r; r = r - 0.0059449087469965745;
        r = x * r; r = r + 1.0024800853984313;
        r = x * r; r = r - 0.00045083818272095844;
    } else {
        r = 0.0;
    }
    if (sign == -1)
        return -r;
    return r;
}

double vlcos(double x)
{
    /* @0x460e34 (956 B): the same reduction as vlsin with cosine's
     * signs (the fourth quadrant stays positive), then three fits over
     * [0, 1.6]. There is no small-argument shortcut. */
    double r;
    int sign;
    while (x < 0.0 || x > 6.283185307179586) {
        if (x < 0.0)
            x += 6.283185307179586;
        else
            x -= 6.283185307179586;
    }
    sign = 1;
    if (x <= 1.5707963267948966) {
        /* first quadrant: as is */
    } else if (x <= 3.141592653589793) {
        x = 3.141592653589793 - x;
        sign = -1;
    } else if (x <= 4.71238898038469) {
        x = x - 3.141592653589793;
        sign = -1;
    } else if (x <= 6.283185307179586) {
        x = 6.283185307179586 - x;
    }
    if (x < 0.5) {
        r = x * 4.898156074539639e-05;
        r = r - 0.0014284285951350773;
        r = x * r; r = r + 1.666059945860798e-05;
        r = x * r; r = r + 0.04166277299356542;
        r = x * r; r = r + 4.9446425184061e-07;
        r = x * r; r = r - 0.5000000308470046;
        r = x * r; r = r + 7.332343308907863e-10;
        r = x * r; r = r + 0.9999999999971404;
    } else if (x < 1.0) {
        r = x * 0.0001349525216808571;
        r = r - 0.0017224692085810258;
        r = x * r; r = r + 0.00047667735280739734;
        r = x * r; r = r + 0.04124008326537836;
        r = x * r; r = r + 0.000243739984716905;
        r = x * r; r = r - 0.5000866337398324;
        r = x * r; r = r + 1.7489942562759486e-05;
        r = x * r; r = r + 0.9999984657472472;
    } else if (x <= 1.6) {
        r = x * 0.0001905859033288075;
        r = r - 0.0021046659556948665;
        r = x * r; r = r + 0.0016228947608151372;
        r = x * r; r = r + 0.03929508055458266;
        r = x * r; r = r + 0.0022590773820347354;
        r = x * r; r = r - 0.5013601575550367;
        r = x * r; r = r + 0.00047119729136391175;
        r = x * r; r = r + 0.9999282934833424;
    } else {
        r = 0.0;
    }
    if (sign == -1)
        return -r;
    return r;
}

double vlasin2(double x)
{
    /* @0x4611f0 (1316 B): asin on [0, 0.78] by six fits. Above 0.78
     * no branch assigns r, so the vendor returns an uninitialised
     * value: in practice $f0 still holds the 0.78 threshold just
     * compared against. vlasin never passes such an argument. */
    double r;
    if (x < 1e-06) {
        r = x;
    } else if (x < 0.1) {
        r = x * 0.047634146588166455;
        r = r - 0.000653790785493188;
        r = x * r; r = r + 0.07506273523166598;
        r = x * r; r = r - 3.1622890951329996e-06;
        r = x * r; r = r + 0.1666667512593056;
        r = x * r; r = r - 1.0987516741714151e-09;
        r = x * r; r = r + 1.0000000000054072;
        r = x * r; r = r - 4.35702357702422e-15;
    } else if (x < 0.25) {
        r = x * 0.08716861679080351;
        r = r - 0.03574421200329953;
        r = x * r; r = r + 0.08908453340542362;
        r = x * r; r = r - 0.00321631652293089;
        r = x * r; r = r + 0.16711677437534983;
        r = x * r; r = r - 3.8167514958074855e-05;
        r = x * r; r = r + 1.0000018034801517;
        r = x * r; r = r - 3.647258373096207e-08;
    } else if (x < 0.45) {
        r = x * 0.3881026294936973;
        r = r - 0.6418824376143143;
        r = x * r; r = r + 0.6222022340412833;
        r = x * r; r = r - 0.2675516849576296;
        r = x * r; r = r + 0.2466242478996193;
        r = x * r; r = r - 0.014500547673683313;
        r = x * r; r = r + 1.001471171275364;
        r = x * r; r = r - 6.423128327703864e-05;
    } else if (x < 0.6) {
        r = x * 2.9750038511527195;
        r = r - 9.160767692970474;
        r = x * r; r = r + 12.726740530466357;
        r = x * r; r = r - 9.880669028243258;
        r = x * r; r = r + 4.85178919054226;
        r = x * r; r = r - 1.3443325309564749;
        r = x * r; r = r + 1.2156721696568638;
        r = x * r; r = r - 0.014901874966849915;
    } else if (x < 0.7) {
        r = x * 21.53242008124682;
        r = r - 88.48004401511267;
        r = x * r; r = r + 158.33300444388652;
        r = x * r; r = r - 158.67284506340562;
        r = x * r; r = r + 96.25388323457383;
        r = x * r; r = r - 35.0933756082207;
        r = x * r; r = r + 8.150341307284693;
        r = x * r; r = r - 0.6265459618579183;
    } else if (x <= 0.78) {
        r = x * 149.78428985736304;
        r = r - 726.870236734718;
        r = x * r; r = r + 1521.2886601710734;
        r = x * r; r = r - 1776.5414426640752;
        r = x * r; r = r + 1249.396662684821;
        r = x * r; r = r - 528.5962875105959;
        r = x * r; r = r + 125.56649199538573;
        r = x * r; r = r - 12.607229912790217;
    }
    return r;
}

double vlsqrt(double x)
{
    /* @0x461714 (132 B): sqrt(x) as 1 / invsqrt(x), using the
     * 0x5f3759df bit trick in single precision with three Newton
     * steps. */
    union { float f; int i; } u;
    float xhalf, y;
    u.f = (float)x;
    xhalf = u.f * 0.5f;
    u.i = 0x5f3759df - (u.i >> 1);
    y = u.f;
    y = y * (1.5f - xhalf * y * y);
    y = y * (1.5f - xhalf * y * y);
    y = y * (1.5f - xhalf * y * y);
    return 1.0f / y;
}

double vlasin(double x)
{
    /* @0x461798 (368 B): the sign goes through x_sign. Above 0.78 it
     * uses asin(x) = pi/2 - 2 asin(sqrt((1 - x) / 2)); |x| > 1 is
     * clamped to 1 (pi/2). */
    double r;
    x_sign = 1;
    if (x < 0.0) {
        x = -x;
        x_sign = -1;
    }
    if (x > 1.0)
        x = 1.0;
    if (x > 0.78)
        r = 1.5707963267948966 - 2.0 * vlasin2(vlsqrt(0.5 - x * 0.5));
    else
        r = vlasin2(x);
    if (x_sign < 0)
        r = -r;
    return r;
}

double xy_to_rad(double x, double y)
{
    /* @0x461908 (424 B): the angle of (x, y) in [0, 2pi). The origin
     * gives 0.0 and points on the y axis give pi/2 or 3pi/2. */
    double r;
    if (fabs(x) < 1e-08) {
        if (fabs(y) < 1e-08)
            return 0.0;
        if (y > 0.0)
            return 1.5707963267948966;
        return 4.71238898038469;
    }
    r = vlasin(y / vlsqrt(x * x + y * y));
    if (x < 0.0)
        r = 3.141592653589793 - r;
    if (r < 0.0)
        r += 6.283185307179586;
    return r;
}

/* vlatan2 @0x461ab0 (1536 B): atan on [0, 1] by seven fits;
 * x < 1e-6 returns x, and x > 1 or NaN returns 0.0. vlatan @0x4620b0
 * (216 B) records the sign in x_sign and maps |x| > 1 to
 * pi/2 - vlatan2(1/x). Moved here from vlpainter.cpp. */
double vlatan2(double x)
{
    double r;
    if (x < 1e-06) {
        r = x;
    } else if (x < 0.03) {
        r = x * -0.14195498580907737;
        r = r - 5.4754595880338085e-05;
        r = x * r; r = r + 0.20000138254023772;
        r = x * r; r = r - 1.6343364534431547e-08;
        r = x * r; r = r - 0.333333333260738;
        r = x * r; r = r + 1.0064345190574642e-13;
        r = x * r; r = r + 0.9999999999999988;
        r = x * r; r = r + 9.4284849038787e-19;
    } else if (x < 0.1) {
        r = x * -0.12620683654117174;
        r = r - 0.004911650137680163;
        r = x * r; r = r + 0.20068473297369677;
        r = x * r; r = r - 5.531901407048248e-05;
        r = x * r; r = r - 0.3333306064915654;
        r = x * r; r = r - 8.087398913059207e-08;
        r = x * r; r = r + 1.0000000013249866;
        r = x * r; r = r - 9.200775558104723e-12;
    } else if (x < 0.2) {
        r = x * -0.06650047636997998;
        r = r - 0.05112110118050926;
        r = x * r; r = r + 0.21656351577734725;
        r = x * r; r = r - 0.003175817318762021;
        r = x * r; r = r - 0.3329543128915229;
        r = x * r; r = r - 2.7759049588925444e-05;
        r = x * r; r = r + 1.000001145419585;
        r = x * r; r = r - 2.042971838922547e-08;
    } else if (x < 0.4) {
        r = x * 0.046181875451849756;
        r = r - 0.2223690250380704;
        r = x * r; r = r + 0.33125721852117695;
        r = x * r; r = r - 0.04693740766391552;
        r = x * r; r = r - 0.32271791981769987;
        r = x * r; r = r - 0.0014899276429021363;
        r = x * r; r = r + 1.000118784589232;
        r = x * r; r = r - 4.1185767688245445e-06;
    } else if (x < 0.6) {
        r = x * 0.0645412302126713;
        r = r - 0.256472689031872;
        r = x * r; r = r + 0.35275709272184264;
        r = x * r; r = r - 0.048884670274871464;
        r = x * r; r = r - 0.326792290937401;
        r = x * r; r = r + 0.0006570328638064865;
        r = x * r; r = r + 0.9996723611532312;
        r = x * r; r = r + 3.0996727206134e-05;
    } else if (x < 0.8) {
        r = x * 0.015305425139346804;
        r = r - 0.05034006736232699;
        r = x * r; r = r - 0.01958328913696583;
        r = x * r; r = r + 0.32723327086984116;
        r = x * r; r = r - 0.5562206452336429;
        r = x * r; r = r + 0.0851468153208555;
        r = x * r; r = r + 0.9822846926030654;
        r = x * r; r = r + 0.0015730674578866566;
    } else if (x <= 1.0) {
        r = x * -0.007074596181701766;
        r = r + 0.0711932301649704;
        r = x * r; r = r - 0.3034288485050042;
        r = x * r; r = r + 0.6968734199711375;
        r = x * r; r = r - 0.8461246921900307;
        r = x * r; r = r + 0.22209013287839754;
        r = x * r; r = r + 0.9462071659713243;
        r = x * r; r = r + 0.00566235128873771;
    } else {
        r = 0.0;
    }
    return r;
}

double vlatan(double x)
{
    double r;
    x_sign = 1;
    if (x < 0.0) {
        x_sign = -1;
        x = -x;
    }
    if (1.0 < x)
        r = 1.5707963267948966 - vlatan2(1.0 / x);
    else
        r = vlatan2(x);
    if (x_sign < 0)
        r = -r;
    return r;
}

int vlround(double x)
{
    /* @0x462188 (240 B): round half away from zero. The vendor has
     * no symbol for it: it is a global function with no callers, so
     * it never got a global GOT entry and stayed out of .dynsym. The
     * name is ours. */
    if (x >= 0.0)
        return (int)floor(x + 0.5);
    return (int)floor(x - 0.5);
}

int random(int n)
{
    /* @0x462278 (156 B): rand() % n, seeding with time(0) on the first
     * call (the flag is a local byte at 0x6442d0 in .data). n <= 0
     * gives 0. */
    static bool first = true;
    if (n <= 0)
        return 0;
    if (first) {
        first = false;
        srand(time(0));
    }
    return rand() % n;
}

double vltan2(double x)
{
    /* @0x462368 (2156 B): tan on [0, 2pi). It folds quadrants into
     * [0, pi/2), flipping x_sign where tan is negative. The poles print
     * "[../vlpublic/vlmath.cpp:<line>]:vltan2 error" and return 0.0.
     * Eight fits cover [0, 0.8], and 0.8 < x < pi/2 uses
     * 1 / tan(pi/2 - x). x >= 2pi folds to a negative value, which
     * the x < 1e-5 test returns as is. A NaN reaches the last branch
     * and recurses without end; vltan only passes [0, 2pi). */
    double r;
    if (x < 1.5707963267948966) {
        /* first quadrant: as is */
    } else if (x == 1.5707963267948966) {
        printf("[%s:%d]:%s error\n", "../vlpublic/vlmath.cpp", 1224, "vltan2");
        return 0.0;
    } else if (x < 3.141592653589793) {
        x = 3.141592653589793 - x;
        x_sign = -x_sign;
    } else if (x < 4.71238898038469) {
        x = x - 3.141592653589793;
    } else if (x == 4.71238898038469) {
        printf("[%s:%d]:%s error\n", "../vlpublic/vlmath.cpp", 1246, "vltan2");
        return 0.0;
    } else {
        x = 6.283185307179586 - x;
        x_sign = -x_sign;
    }
    if (x < 1e-05) {
        r = x;
    } else if (x < 0.03) {
        r = x * 0.05443708378340825;
        r = r - 4.43424607608362e-05;
        r = x * r; r = r + 0.13333512629262648;
        r = x * r; r = r - 3.735877671280641e-08;
        r = x * r; r = r + 0.33333333373973617;
        r = x * r; r = r - 2.1179618388961208e-12;
        r = x * r; r = r + 1.0000000000000042;
        r = x * r; r = r - 9.799700778363416e-19;
    } else if (x < 0.15) {
        r = x * 0.060775079098999256;
        r = r - 0.002788879010070547;
        r = x * r; r = r + 0.1338637573725828;
        r = x * r; r = r - 5.741159369172799e-05;
        r = x * r; r = r + 0.33333705160733346;
        r = x * r; r = r - 1.4184636184209898e-07;
        r = x * r; r = r + 1.0000000029216243;
        r = x * r; r = r - 2.490649006481327e-11;
    } else if (x < 0.3) {
        r = x * 0.10295267363249955;
        r = r - 0.05295071775864788;
        r = x * r; r = r + 0.16036193172191374;
        r = x * r; r = r - 0.008050647343449985;
        r = x * r; r = r + 0.33481287804475623;
        r = x * r; r = r - 0.00016588744536961963;
        r = x * r; r = r + 1.0000104359300088;
        r = x * r; r = r - 2.8293408857460456e-07;
    } else if (x < 0.4) {
        r = x * 0.2089690583014791;
        r = r - 0.27404493529762164;
        r = x * r; r = r + 0.36013946233924227;
        r = x * r; r = r - 0.10937456417700815;
        r = x * r; r = r + 0.36594146087522783;
        r = x * r; r = r - 0.00595364973529891;
        r = x * r; r = r + 1.0006129215493063;
        r = x * r; r = r - 2.7345521542043727e-05;
    } else if (x < 0.5) {
        r = x * 0.4072101913738768;
        r = r - 0.8380576398410029;
        r = x * r; r = r + 1.0504801496297516;
        r = x * r; r = r - 0.580528798984534;
        r = x * r; r = r + 0.559558727910662;
        r = x * r; r = r - 0.05385325434037008;
        r = x * r; r = r + 1.0072171641968537;
        r = x * r; r = r - 0.00041875339547509105;
    } else if (x < 0.6) {
        r = x * 0.8557474429041292;
        r = r - 2.429791730400905;
        r = x * r; r = r + 3.477230011630814;
        r = x * r; r = r - 2.640856868886034;
        r = x * r; r = r + 1.6115079158420875;
        r = x * r; r = r - 0.37682415704729966;
        r = x * r; r = r + 1.0624222595885655;
        r = x * r; r = r - 0.0044710048374433375;
    } else if (x < 0.7) {
        r = x * 1.9510886835299004;
        r = r - 7.0888284220414235;
        r = x * r; r = r + 11.984637523932234;
        r = x * r; r = r - 11.285345127154422;
        r = x * r; r = r + 6.890202355104954;
        r = x * r; r = r - 2.31386093895326;
        r = x * r; r = r + 1.457904664184483;
        r = x * r; r = r - 0.03912606354339554;
    } else if (x <= 0.8) {
        r = x * 4.900707771399173;
        r = r - 21.717390317620758;
        r = x * r; r = r + 43.11555713776763;
        r = x * r; r = r - 48.13466303579288;
        r = x * r; r = r + 33.091648898595835;
        r = x * r; r = r - 13.504785016119218;
        r = x * r; r = r + 4.1162633649249205;
        r = x * r; r = r - 0.31005108709725093;
    } else {
        r = 1.0 / vltan2(1.5707963267948966 - x);
    }
    return r;
}

double vltan(double x)
{
    /* @0x462bd4 (200 B): the sign goes through x_sign. x is reduced
     * modulo 2pi by truncating x / 2pi, and vltan2's sign flips are
     * applied on return. */
    double d = x, r;
    x_sign = 1;
    if (x < 0.0) {
        d = -x;
        x_sign = -1;
    }
    d = d / 6.283185307179586;
    r = vltan2((d - (int)d) * 6.283185307179586);
    if (x_sign == -1)
        r = -r;
    return r;
}
