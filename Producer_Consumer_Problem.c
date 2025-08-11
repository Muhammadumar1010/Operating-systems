#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int in = 0, out = 0;
int empty_slots = BUFFER_SIZE, full_slots = 0;
pthread_mutex_t mutex;

void wait(int *semaphore) {
    while (*semaphore <= 0);
    (*semaphore)--;
}

void signal(int *semaphore) {
    (*semaphore)++;
}

void *producer(void *arg) {
    int item;
    while (1) {
        item = rand() % 100; // Produce an item
        if(empty_slots <= 0) {
            printf("Buffer is full\n");
            break;
        }
        wait(&empty_slots);
        pthread_mutex_lock(&mutex);

        buffer[in] = item;
        printf("Produced: %d\n", item);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        signal(&full_slots);

        sleep(1); // Simulate production time
    }
}

void *consumer(void *arg) {
    int item;
    while (1) {
        if(full_slots <= 0) {
            printf("Buffer is empty\n");
            break;
        }
        wait(&full_slots);
        pthread_mutex_lock(&mutex);

        item = buffer[out];
        printf("Consumed: %d\n", item);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);
        signal(&empty_slots);

        sleep(1); // Simulate consumption time
    }
}

int main() {
    pthread_t producer_thread, consumer_thread;

    pthread_mutex_init(&mutex, NULL);

    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    pthread_mutex_destroy(&mutex);

    return 0;
}
