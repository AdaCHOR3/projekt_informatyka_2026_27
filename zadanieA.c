#include <stdio.h>
#include <time.h>
#include <math.h>
#include <stdlib.h>


struct Stacja {
    int id;
    char nazwa[40];
    char lokalizacja[60];
};

struct Pomiar {
    char czas[40];
    float temperatura;
    float wilgotnosc;
    float cisnienie;
};

struct Rekord {
    struct Stacja stacja;
    struct Pomiar pomiar;
};

int main() {
    struct Stacja s1[2] = {{1, "Gdańsk Wrzeszcz", "Grunwaldzka"},{2, "Gdańsk Orunia", "Przyjemna"}};
    struct Rekord dane[50];

    srand(time(NULL));

    float t_max = -40.0;
    float t_min = 40.0;
    float avg_hum = 0.0;
    float avg_press = 0.0;
    for(int i=0;i<10;i++){
        dane[i].pomiar.temperatura = rand()%70 - 35;
        dane[i].pomiar.wilgotnosc = 40 + rand()%51;
        dane[i].pomiar.cisnienie = rand()%70 + 960;
        time_t czas;
        time(&czas);
        strcpy(dane[i].pomiar.czas, ctime(&czas));
        int n = strlen(dane[i].pomiar.czas);
        dane[i].pomiar.czas[n-1] = 0;
        dane[i].stacja=s1[i%2];
        if (t_max < dane[i].pomiar.temperatura) {
            t_max = dane[i].pomiar.temperatura;
        }
        if (t_min > dane[i].pomiar.temperatura) {
            t_min = dane[i].pomiar.temperatura;
        }
        avg_hum = dane[i].pomiar.wilgotnosc + avg_hum;
        avg_press = dane[i].pomiar.cisnienie + avg_press;
    }

    avg_hum = avg_hum / 10;
    avg_press = avg_press / 10;

    for(int i=0;i<10;i++) {
        printf("id: %d, nazwa: %s, miejsce: %s\n", i, dane[i].stacja.nazwa, dane[i].stacja.lokalizacja);
        printf("%s, t: %f, h: %f, p: %f\n", dane[i].pomiar.czas, dane[i].pomiar.temperatura, dane[i].pomiar.wilgotnosc, dane[i].pomiar.cisnienie);
    }
    printf("Najwyższa odnotowana temperatura: %f\nNajniższa odnotowana temperatura: %f\nŚrednie ciśnienie: %f\nŚrednia wilgotność: %f", t_max, t_min, avg_press, avg_hum);
    return 0;
}