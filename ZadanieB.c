#include <stdio.h>
#include <time.h>
#include <math.h>
#include <stdlib.h>

struct ProbaMocy {
    int id;
    char czas[40];
    int moc;
};

int main() {
    struct ProbaMocy p[8];
    srand(time(NULL));
    float avg_power;
    for (int i; i<8; i++) {
    time_t currentTime;
    time(&currentTime);
    strcpy(p[i].czas, ctime(&currentTime));
    p[i].moc = rand()%700 + 100;
    }

    for(int i=0;i<8;i++) {
        printf("%s, id:%d, %f", p[i].czas, p[i].id, p[i].moc);
    }
    return 0;
}