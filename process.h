#ifndef PROCESS_H
#define PROCESS_H

typedef struct {
    int pid;
    char name[256];
    float cpu;
    float mem;
} ProcessInfo;

#define MAX_PROCESSES 1024

int get_process_list(ProcessInfo out[], int max);

#endif