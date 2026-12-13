// TODO:
// - define file / stdout
//   - if null , default file_output_name

#ifndef CBENCH_H_
#define CBENCH_H_

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

typedef struct timeval cbench_time;

cbench_time *start_cbench(void);
void end_cbench(cbench_time *);

#endif // CBENCH_H

#ifdef CBENCH_IMPLEMENTATION

#define USEC_PER_SEC    (1'000'000UL)
#define SEC_PER_MIN     (60UL)
#define USEC_PER_MIN    (SEC_PER_MIN * USEC_PER_SEC)
#define MIN_PER_HOUR    (60UL)
#define USEC_PER_HOUR   (MIN_PER_HOUR * USEC_PER_MIN)

cbench_time *start_cbench(void)
{
    int ret = 0;
    cbench_time *start_time = malloc(sizeof(cbench_time));
    if ( (ret = gettimeofday((struct timeval*)start_time, NULL)) != 0) {
        perror("[Error] start_cbench");
        free(start_time);
        start_time=NULL;
    }
    return(start_time);
}

void end_cbench(cbench_time *start_time)
{

    int ret = 0;
    cbench_time *end_time = malloc(sizeof(cbench_time));
    ret = gettimeofday((struct timeval*)end_time, NULL);
    if (ret != 0 || start_time == NULL){
        perror("wtf mate?\n");
        goto leave;
    }

    unsigned diff_sec  = end_time->tv_sec  - start_time->tv_sec;
    unsigned diff_usec = end_time->tv_usec - start_time->tv_usec;
    // difference conversion to microseconds 1sec = 1'000'000usec
    //                                              usec = microsec
    //                                              msec = millisec
    unsigned total_usec = ((diff_sec * USEC_PER_SEC) + diff_usec);

    unsigned hours = (total_usec / USEC_PER_HOUR);
    total_usec %= USEC_PER_HOUR;

    unsigned mins = (total_usec / USEC_PER_MIN);
    total_usec %= USEC_PER_MIN;

    unsigned secs = (total_usec / USEC_PER_SEC);
    total_usec %= USEC_PER_SEC;

    printf("elapsed: %s%u:%s%u:%s%u.%u\n"
            ,hours < 10 ? "0" : "" ,hours
            ,mins  < 10 ? "0" : "" ,mins
            ,secs  < 10 ? "0" : "" ,secs
            ,total_usec);

leave:
    free(start_time);
    free(end_time);
    return;
}

#endif // CBENCH_IMPLEMENTATION
