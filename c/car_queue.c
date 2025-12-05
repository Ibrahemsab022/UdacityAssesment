#include <stdbool.h>
#include <stdio.h>
#include "car_queue.h"

void initQueue(carQueue_S *q)
{
    q->size = 0;

    // Init all other queue variables
    q->front = 0;
    q->rear = 0;
    
    for (int i = 0; i < DIR_COUNT; i++)
    {
        q->directionCount[i] = 0;
    }
}

bool isQueueFull(carQueue_S *q)
{
    // Add: Return if queue is full or not
    return q->size == CAR_QUEUE_CAPACITY;
}


bool isQueueEmpty(carQueue_S *q)
{
    // Add: Return if queue is empty or not
    return (q->size == 0);
}

bool enqueue(carQueue_S *q, car_S car)
{
    // Add: Queue a new car
    if (isQueueFull(q))
    {
        return false;
    }
    
    if (isQueueDirFull(q, car.direction))
    {
        return false;
    }
    
    q->cars[q->rear] = car;
    q->rear = (q->rear + 1) % CAR_QUEUE_CAPACITY;
    q->size++;
    
    q->directionCount[car.direction]++;
    
    return true;

}

bool dequeue(carQueue_S *q, car_S *carOut)
{
    // Add: Remove passed car from queue
    if (isQueueEmpty(q))
    {
        return false;
    }
    
    *carOut = q->cars[q->front];
    
    q->front = (q->front + 1) % CAR_QUEUE_CAPACITY;
    q->size--;
    
    q->directionCount[carOut->direction]--;
    
    return true;
}

bool isQueueDirFull(carQueue_S *q, direction_E dir)
{
    // Add: Check if passed queue direction is full or not
    return (q->directionCount[dir] >= 2);
}

void printQueue(const carQueue_S *q)
{
    printf("Queue: ");

    if (q->size == 0)
    {
        printf("0\n");
        return;
    }

    int count = 0;
    int index = q->front;
    while (count < q->size)
    {
        direction_E dir = q->cars[index].direction;
        printf("%s ", DIRECTION_NAMES[dir]);

        index = (index + 1) % CAR_QUEUE_CAPACITY;
        count++;
    }
    printf("\n");
}


