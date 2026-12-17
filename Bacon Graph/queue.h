/*
 * File: queue.h
 * Author: Daniel Shapiro
 * Purpose: Defines the queueStruct and has function from queue.c that are
 * allowed to be used in other program files.
 */
#include <stdbool.h>
#include "baconGraph.h"
 
#ifndef QUEUE_H
#define QUEUE_H

/*
 * queueStruct -- Has 2 members: an actorNode pointer 'actorPtr' and a struct
 * queueStruct pointer 'nextQueuedItem'. Struct represents a singular queued
 * item that points to an actorNode.
 */
typedef struct queueStruct {
	
	actorNode* actorPtr; // Pointer to the actor (queued item)
	struct queueStruct* nextQueuedItem; // pointer to the next item in queue
	
} queueNode;

bool isQueueEmpty();

void enqueue(actorNode* actor);

actorNode* dequeue();

void clearQueue();

void printQueue();

#endif
