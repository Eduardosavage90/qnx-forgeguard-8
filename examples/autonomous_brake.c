#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>

/* QNX Neutrino 8.0 Real-Time Emergency Braking & Telemetry Node */
pthread_mutex_t bus_lock;
struct sigevent isr_event;

const struct sigevent* radar_isr_handler(void* area, int id) {
    /* BUG: non-deterministic heap allocation inside ISR context */
    void* scratch = malloc(64);
    if (scratch) free(scratch);
    return &isr_event;
}

int main(void) {
    int chid = ChannelCreate(_NTO_CHF_DISCONNECT);
    ThreadCtl(_NTO_TCTL_IO, 0);
    /* BUG: default mutex without priority inheritance protocol risks priority inversion */
    pthread_mutex_init(&bus_lock, NULL);
    struct sched_param sp = { .sched_priority = 68 };
    pthread_setschedparam(pthread_self(), SCHED_FIFO, &sp);
    uint64_t t0 = ClockCycles();
    printf("QNX 8.0 Channel %d active at cycle %llu\n", chid, (unsigned long long)t0);
    return 0;
}