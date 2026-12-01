#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <sys/utsname.h>
#include <unistd.h>

static void print_dt_string(const char *path, const char *label) {
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        printf("%-18s: <unavailable: %s>\n", label, strerror(errno));
        return;
    }

    char buf[256] = {0};
    size_t n = fread(buf, 1, sizeof(buf) - 1, fp);
    fclose(fp);

    /* Device tree string lists separate items with '\0'; replace internal NULs with ", " */
    printf("%-18s: ", label);
    for (size_t i = 0; i < n; ++i) {
        if (buf[i] == '\0') {
            if (i + 1 < n && buf[i + 1] != '\0') {
                printf(", ");
            }
        } else {
            putchar(buf[i]);
        }
    }
    putchar('\n');
}

int main(void) {
    struct utsname uts;
    struct sysinfo si;

    printf("=============================================\n");
    printf("  LubanCat-5 (RK3588) Cross-Compile Smoke Test\n");
    printf("=============================================\n");

    if (uname(&uts) == 0) {
        printf("%-18s: %s %s\n", "Kernel", uts.sysname, uts.release);
        printf("%-18s: %s\n", "Architecture", uts.machine);
        printf("%-18s: %s\n", "Hostname", uts.nodename);
    }

    long nprocs = sysconf(_SC_NPROCESSORS_ONLN);
    if (nprocs > 0) {
        printf("%-18s: %ld\n", "Online CPUs", nprocs);
    }

    if (sysinfo(&si) == 0) {
        unsigned long long total_mb =
            ((unsigned long long)si.totalram * si.mem_unit) / (1024ULL * 1024ULL);
        unsigned long long free_mb =
            ((unsigned long long)si.freeram * si.mem_unit) / (1024ULL * 1024ULL);
        printf("%-18s: %llu MiB (free: %llu MiB)\n", "RAM", total_mb, free_mb);
    }

    print_dt_string("/proc/device-tree/model", "DT Model");
    print_dt_string("/proc/device-tree/compatible", "DT Compatible");

    printf("=============================================\n");
    return 0;
}
