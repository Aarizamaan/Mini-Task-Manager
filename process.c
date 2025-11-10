#include "process.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_process_list(ProcessInfo out[], int max)
{
    FILE *fp = popen("ps -axo pid,comm,%cpu,%mem", "r");
    
    if(!fp)
        return 0;

    char line[512];
    int count = 0;

    fgets(line, sizeof(line), fp);

    while(fgets(line, sizeof(line), fp) && count < max) {
        ProcessInfo *p = &out[count];
        sscanf(line, "%d %255s %f %f", &p->pid, p->name, &p->cpu, &p->mem);
        count ++;
    }

    pclose(fp);
    return count;
}