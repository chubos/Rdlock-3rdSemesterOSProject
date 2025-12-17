#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

pthread_rwlock_t blokada = PTHREAD_RWLOCK_INITIALIZER;
int dane = 0;

time_t czas_start;

void znacznik_czasu() {
    printf("(czas = %lds) ", time(NULL) - czas_start);
}

void* czytanie(void* arg) {
    long id = (long)arg;

    znacznik_czasu();
    printf("Czytelnik %ld: Próba uzyskania blokady odczytu...\n", id);

    pthread_rwlock_rdlock(&blokada);

    znacznik_czasu();
    printf("Czytelnik %ld: Uzyskano blokadę odczytu. Wartość zmiennej: %d\n",
           id, dane);

    sleep(2);

    znacznik_czasu();
    printf("Czytelnik %ld: Koniec odczytu. Wartość zmiennej: %d\n",
           id, dane);

    pthread_rwlock_unlock(&blokada);

    znacznik_czasu();
    printf("Czytelnik %ld: Zwolniono blokadę odczytu.\n", id);

    return NULL;
}


void* pisanie(void* arg) {
    long id = (long)arg;

    znacznik_czasu();
    printf("Pisarz %ld: Próba uzyskania blokady zapisu...\n", id);

    pthread_rwlock_wrlock(&blokada);

    znacznik_czasu();
    printf("Pisarz %ld: Uzyskano blokadę zapisu. Zmieniam wartość zmiennej...\n", id);

    dane++;
    sleep(3);

    znacznik_czasu();
    printf("Pisarz %ld: Koniec zapisu. Nowa wartość zmiennej: %d\n",
           id, dane);

    pthread_rwlock_unlock(&blokada);

    znacznik_czasu();
    printf("Pisarz %ld: Zwolniono blokadę.\n", id);

    return NULL;
}

int main() {
    czas_start = time(NULL);
    printf("\nStart programu. Początkowa wartość zmiennej: %d\n\n", dane);

    pthread_t czytelnik1, czytelnik2, czytelnik3, pisarz1;

    pthread_create(&czytelnik1, NULL, czytanie, (void*)1L);
    pthread_create(&czytelnik2, NULL, czytanie, (void*)2L);

    sleep(1);

    pthread_create(&pisarz1, NULL, pisanie, (void*)3L);

    sleep(2);

    pthread_create(&czytelnik3, NULL, czytanie, (void*)3L);

    pthread_join(czytelnik1, NULL);
    pthread_join(czytelnik2, NULL);
    pthread_join(czytelnik3, NULL);
    pthread_join(pisarz1, NULL);

    pthread_rwlock_destroy(&blokada);

    printf("\nKoniec programu. Ostateczna wartość zmiennej: %d\n\n", dane);

    return 0;
}
