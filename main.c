#include <stdio.h>
#include "process.h"

int main() {
    ProcessInfo list[MAX_PROCESSES];
    int n = get_process_list(list, MAX_PROCESSES);

    printf("PID\tCPU\tMEM\tNAME\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%.1f\t%.1f\t%s\n", list[i].pid, list[i].cpu, list[i].mem, list[i].name);
    }

    return 0;
}
