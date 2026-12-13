#include <unistd.h>
#define CBENCH_IMPLEMENTATION
#include "cbench.h"

void test01(void)
{
    cbench_time *start = start_cbench();
    sleep(3);
    end_cbench(start);

    printf("\n");
}

void test02(void)
{
    unsigned long z=0;
    printf("count 1_000_000\n");
    cbench_time *start = start_cbench();
    for (unsigned long i=0; i < 1'000'000UL; ++i) z=i;
    end_cbench(start);

    z=0;
    printf("count 1_000_000_000\n");
    start = start_cbench();
    for (unsigned long i=0; i < 1'000'000'000UL; ++i) z=i;
    end_cbench(start);
}

int main(void)
{
    test01();
    test02();

    return(0);
}
