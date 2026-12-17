/*
 * File: queue.c
 * Author: Daniel Shapiro
 * Purpose: Program is the queue for actor nodes. It has function for enqueue,
 * dequeue and isEmpty. It has a printer function to print a string
 * representation of the queue and a clearQueue function to clear the queue.
 */

#include "queue.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

// Global variable to point to the head and tail of the queue
queueNode* headOfQueue = NULL;
queueNode* endOfQueue = NULL;

/*
 * createQueueNode(actor) - Takes in an actorNode pointer 'actor'. Function
 * creates a queueNode and assigns its actorPtr member to 'actor' and it
 * defaults the nextQueuedItem member to NULL. Function returns a queueNode
 * pointer of the newly created queueNode.
 */
static queueNode* createQueueNode(actorNode* actor) {
	
	// Malloc the space for the new queue node
	queueNode* newQueuedItem = malloc(sizeof(queueNode));
	
	if (newQueuedItem == NULL) {
		fprintf(stderr, "Out of memory!\n");
		exit(1);
	}
	
	newQueuedItem->actorPtr = actor; // Add the actor to the queue node
	newQueuedItem->nextQueuedItem = NULL; // Default next item to NULL
	
	return newQueuedItem;
}

/*
 * isQueueEmpty() -- Returns a boolean, true when the queue is empty and false
 * otherwise.
 */
bool isQueueEmpty() {
	return (headOfQueue == NULL) && (endOfQueue == NULL);
}

/*
 * enqueue(actor) -- Takes in an actorNode pointer 'actor'. Function enqueues
 * the 'actor' by creating a queueNode from createQueueNode function and puts
 * the 'actor' into the queue. Function does not return.
 */
void enqueue(actorNode* actor) {
	
	queueNode* newQueueNode = createQueueNode(actor); // Create the queue node
	
	// If the queue is empty 
	if (isQueueEmpty()) {
		
		// Add the first item to the queue
		headOfQueue = newQueueNode; 
		endOfQueue = newQueueNode;
	}
	
	// Add new item to the end and move the end pointer to it
	else {
		endOfQueue->nextQueuedItem = newQueueNode;
		endOfQueue = newQueueNode;
	}
}

/*
 * dequeue() -- Function dequeues a queueNode from the queue and returns a
 * actorNode pointer that was at the start of the queue. If the queue is empty
 * NULL is returned
 */
actorNode* dequeue() {
	
	if (isQueueEmpty()) {
		return NULL; // When the queue is empty (can't dequeue anything)
	}
	
	queueNode* dequeuedNode = headOfQueue; // save the dequeued node
	
	// Retrieve the actor at the start of the queues
	actorNode* dequeuedActor = dequeuedNode->actorPtr;
	
	// Move the headOfQueue ptr to the next queued item
	headOfQueue = dequeuedNode->nextQueuedItem;
	
	if (dequeuedNode == endOfQueue) {
		endOfQueue = NULL; // set the endOfQueue to NULL when last item in Queue
	}
	
	free(dequeuedNode); // Free the queued node
	return dequeuedActor; // return the actorNode
}

/*
 * clearQueue() -- Function loops calling the dequeue function unitl the queue
 * is empty. Function does not return.
 */
void clearQueue() {
	
	// Loop dequeuing until the queue is empty
	while (!isQueueEmpty()) {
		dequeue();
	}
}

/*
 * printQueue() -- Prints the Queue to stdout. Function does not return.
 */
void printQueue() {
	queueNode* currQueuedItem = headOfQueue; // start at the head of the Queue
	
	// Loop through the items and print them
	while (currQueuedItem != NULL) {
		printf("%s --> ", currQueuedItem->actorPtr->name);
		currQueuedItem = currQueuedItem->nextQueuedItem;	
	}
	printf("NULL\n"); // end of queue points to NULL
}
