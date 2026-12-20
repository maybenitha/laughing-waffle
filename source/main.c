#include <stdio.h>

int main(void) {
    FILE *f = fopen("/dev_hdd0/tmp/dawn_test.txt", "w");
    if (f) { fprintf(f, "hello from ps3\n"); fclose(f); }
    f = fopen("/dev_hdd0/game/DAWN00001/USRDIR/test.txt", "w");
    if (f) { fprintf(f, "hello usrdir\n"); fclose(f); }
    return 0;
}
