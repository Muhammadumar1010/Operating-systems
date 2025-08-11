#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5 // Maximum size of the buffer

// Shared buffer and control variables
int buffer[BUFFER_SIZE];
int in = 0, out = 0; // "in" is the index for the producer, "out" for the consumer
int empty_slots = BUFFER_SIZE, full_slots = 0; // Semaphores for empty and full slots
pthread_mutex_t mutex; // Mutex for critical section

// Custom wait function for semaphores
void wait(int *semaphore) {
    while (*semaphore <= 0); // Busy wait until the semaphore is greater than 0
    (*semaphore)--; // Decrement the semaphore
}

// Custom signal function for semaphores
void signal(int *semaphore) {
    (*semaphore)++; // Increment the semaphore
}

// Producer thread function
void *producer(void *arg) {
    int item;
    while (1) {
        item = rand() % 100; // Produce an item (random number)
        wait(&empty_slots); // Wait until there is space in the buffer
        pthread_mutex_lock(&mutex); // Enter critical section

        buffer[in] = item; // Add the item to the buffer
        printf("Produced: %d\n", item);
        in = (in + 1) % BUFFER_SIZE; // Move to the next buffer slot

        pthread_mutex_unlock(&mutex); // Exit critical section
        signal(&full_slots); // Signal that a new item is available

        sleep(1); // Simulate production time
    }
}

// Consumer thread function
void *consumer(void *arg) {
    int item;
    while (1) {
        wait(&full_slots); // Wait until there is an item in the buffer
        pthread_mutex_lock(&mutex); // Enter critical section

        item = buffer[out]; // Remove the item from the buffer
        printf("Consumed: %d\n", item);
        out = (out + 1) % BUFFER_SIZE; // Move to the next buffer slot

        pthread_mutex_unlock(&mutex); // Exit critical section
        signal(&empty_slots); // Signal that a buffer slot is empty

        sleep(1); // Simulate consumption time
    }
}

// Main function
int main() {
    pthread_t producer_thread, consumer_thread; // Threads for producer and consumer

    pthread_mutex_init(&mutex, NULL); // Initialize the mutex

    // Create the producer and consumer threads
    pthread_create(&producer_thread, NULL, producer, NULL);
    pthread_create(&consumer_thread, NULL, consumer, NULL);

    // Wait for the threads to finish (in this example, they run indefinitely)
    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    pthread_mutex_destroy(&mutex); // Destroy the mutex

    return 0;
}
