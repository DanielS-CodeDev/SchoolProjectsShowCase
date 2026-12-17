/*
 * File: baconGraph.c
 * Author: Daniel Shapiro
 * Purpose: Program creates, frees and traverses the bacon graoh. The nodes of
 * the graph are the actors and the edges are movie names. The actors is its
 * own adjacency list. The actors are linked together and each have a Linked
 * List of movies they are in which point to the movie nodes in the movie
 * adjacency list. The movie adjacency list the movies are linked together and
 * the movie nodes all have their own Linked List of actors in the movie that
 * point to the actor nodes in the actor adjacency list.
 */

#include "baconGraph.h"
#include "queue.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

/* 
 * createMovieNode(title) -- Takes in a character pointer 'inputTitle'. Function
 * creates a movieNode and defines the title member based on input and it
 * also defaults the nextMovieNode and caseList pointers to NULL. Function
 * returns a movieNode pointer to the newly created movie node.
 */
static movieNode* createMovieNode(char* inputTitle) {
	
	movieNode* newMovie = malloc(sizeof(movieNode)); // allocate space for node
	
	if (newMovie == NULL) {
		fprintf(stderr, "Out of memory!\n");
		exit(1);
	}
	
	newMovie->title = strdup(inputTitle); //Copy over inputTitle to malloc space
	
	if (newMovie->title == NULL) {
		fprintf(stderr, "Out of memory!\n");
		exit(1);
	}
	
	newMovie->nextMovieNode = NULL; // Default the next movie to NULL
	newMovie->castList = NULL; // Default the cast list to NULL
	
	return newMovie;
}

/*
 * createActorNode(inputName) -- Takes in a character pointer 'inputName'.
 * Function creates an actorNode and defines members of the struct. It assigns
 * the name member to 'inputName', it defaults movieList, nextActor,
 * parentActorPtr and parentMoviePtr member to NULL. It also defaults the
 * isQueued member to false and the level to 0. Function returns an actorNode
 * pointer to the newly created actorNode.
 */
static actorNode* createActorNode(char* inputName) {
	
	actorNode* newActor = malloc(sizeof(actorNode)); // allocate space for node
	
	if (newActor == NULL) {
		fprintf(stderr, "Out of memory!\n");
		exit(1);
	}
	
	newActor->name = strdup(inputName); // Copy over inputName to malloc space
	
	if (newActor->name == NULL) {
		fprintf(stderr, "Out of memory!\n");
		exit(1);
	}
	
	newActor->movieList = NULL; // default actor's movie list to NULL
	newActor->nextActor = NULL; // default the next actor to NULL
	
	// These will be set in the BFS algo.
	newActor->parentActorPtr = NULL; // default parent actor to NULL
	newActor->parentMoviePtr = NULL; // default the parent movie to NULL
	
	newActor->isQueued = false; // default the flag to say its not been in queue
	newActor->level = 0; // default the level to 0
	
	return newActor;
}

/*
 * addMovieNode(headMovie, title) -- Takes in a movieNode pointer 'headMovie'
 * and a character pointer 'title'. Function calls the createMovieNode function
 * to create a new movieNode. Once created the function prepends the new movie 
 * node to the front of the movie node Linked List. Function returns a movieNode
 * pointer to the newly assigned head.
 */
movieNode* addMovieNewMovie(movieNode* headMovie, char* title) {
	
	// Create the newMovie Node
	movieNode* newMovie = createMovieNode(title);
	
	// Set the newMovie next to the current head node
	newMovie->nextMovieNode = headMovie;
	
	// Move the head pointer to point to the newMovie
	headMovie = newMovie;
	
	return headMovie;
}

/*
 * checkIfActorExistsAlready(headActor, name) -- Takes in a actorNode pointer
 * 'headActor' and a character pointer 'name'. Function loops through the actor
 * node list and checks if a actor node already exists with a name 'name'. If so
 * then a boolean true is returned else false is returned. Names are case
 * sensitive and whitespace sensitive.
 */
static bool checkIfActorExistsAlready(actorNode* headActor, char* name) {
	
	actorNode* currNode = headActor;
	
	while (currNode != NULL) {
	
		// If the string names equal
		if (strcmp(currNode->name, name) == 0) {
			return true;
		}
		currNode = currNode->nextActor; // Advance to the next actor node
	}
	return false;
}

/*
 * retrieveActorWithName(headActor, name) -- Takes in an actorNode pointer
 * 'headActor' and a character pointer 'name'. Loops through the list of actor
 * node's and returns an actorNode pointer to an actor node with the same
 * 'name'. If an actor node with 'name' does not exist then NULL is returned.
 * Names are case sensitive and whitespace sensitive.
 */
actorNode* retrieveActorWithName(actorNode* headActor, char* name) {
	actorNode* currNode = headActor;
	actorNode* retrieved = NULL; // Node that has the same name as 'name'
	
	while (currNode != NULL) {
		
		// If the names match, case sensitive, break out of loop
		if (strcmp(currNode->name, name) == 0) {
			retrieved = currNode;
			break;
		}
		currNode = currNode->nextActor;
	}
	return retrieved; // pointer to actor node with same name as 'name'
}

/*
 * addActor(head, str) -- Takes in an actorNode pointer 'headActor' and a
 * character pointer 'name'. Function first checks if an actorNode already
 * exists with the same 'name' by calling the checkIfActorExistsAlready
 * function. If an actorNode with the same 'name' does not exist then the
 * function creates a new actor node by calling the createActorNode. The
 * function prepends the newly created actor node to the head of the actorNode
 * Linked List. If an actorNode with the same 'name' already exists nothing
 * happends. Function returns an actorNode pointer to the head of the Linked
 * List.
 */
actorNode* addActor(actorNode* headActor, char* name) {
	
	// If the actor is not in the list add (prepend) them
	if (!checkIfActorExistsAlready(headActor, name)) {
		
		// Create a new actor node
		actorNode* newActor = createActorNode(name);
		
		// Set the newActor next to the current head node
		newActor->nextActor = headActor;
		
		// Move the head pointer to point to the newActor
		headActor = newActor;
	}

	return headActor; // always return the head to the actor LL
}

/*
 * createCastPointerNode(actor) -- Takes in an actorNode pointer 'actor'.
 * Function creates a castPtrNode and assigns teh actorPtr member to point to
 * 'actor'. The nextCastNode member is defaulted to NULL. Function returns a
 * castPtrNode pointer to the newly created castPtrNode.
 */
castPtrNode* createCastPointerNode(actorNode* actor) {
	
	// Create the cast node
	castPtrNode* castNode = malloc(sizeof(castPtrNode));
	
	if (castNode == NULL) {
		fprintf(stderr, "Out of memory!\n");
		exit(1);
	}
	
	castNode->actorPtr = actor; // pointer to the actor node
	castNode->nextCastNode = NULL; // default the next cast node to NULL
	return castNode;
}

/*
 * addActorToMovie(movie, actor) -- Takes in a moiveNode pointer 'movie' and a
 * actorNode pointer 'actor'. Function assumes the actor is not in the cast list
 * yet. Function calls the createCastPointerNode function to create the cast
 * pointer node. Then the node is prepended to the movie node's 'nextCastNode'
 * list. Function does not return.
 */
void addActorToMovie(movieNode* movie, actorNode* actor) {
	
	// Create the castPtrNode assuming actor is not yet have one for the movie
	castPtrNode* castNode = createCastPointerNode(actor);
	
	// Prepend the new cast node to the front of the list
	castNode->nextCastNode = movie->castList;
	
	// Move the head of the cast list to point to the castNode
	movie->castList = castNode;
}

/*
 * isActorInCastList(movie, actor) -- Function takes in a movieNode pointer
 * 'movie' and a actorNode pointer 'actor'. Function loops through the 'movie's
 * castList member to see if the actor is already in the cast list. If the actor
 * is already in the cast list then the function returns a boolean true. If the
 * actor is not in the cast list then the funtion returns false.
 */
bool isActorInCastList(movieNode* movie, actorNode* actor) {
	
	castPtrNode* currCastMember = movie->castList;
	while (currCastMember != NULL) {
		
		// Check to see if both actor pointers are the same
		if (currCastMember->actorPtr == actor) {
			return true; // when the pointer are the same
		}
		currCastMember = currCastMember->nextCastNode;
	}
	return false;
}

/*
 * createMoviePtrNode(movie) -- Takes in a movieNode pointer 'movie'. Function
 * creates a moviePtrNode and assigns the moviePtr member to point at 'movie'.
 * The function also sets the nextMoviePtr to NULL as default. The function
 * returns the newly created moviePtrNode.
 */
moviePtrNode* createMoviePtrNode(movieNode* movie) {
	
	// Create the movie node
	moviePtrNode* movieNode = malloc(sizeof(moviePtrNode));
	
	if (movieNode == NULL) {
		fprintf(stderr, "Out of memory!\n");
		exit(1);
	}
	
	movieNode->moviePtr = movie; // have the pointer point to the movie node
	movieNode->nextMoviePtr = NULL; // default next movie to null
	
	return movieNode;
}

/*
 * addMoviePtrToActor(actor, actorMoviePtr) -- Takes in an actorNode pointer
 * 'actor' and a moviePtrNode pointer 'actorMoviePtr'. Function assumes that the
 * actor does not have the movie already in their movieList member list. The
 * function prepends the 'actorMoviePtr' to the actor nodes movieList member.
 * The function does not return.
 */
void addMoviePtrToActor(actorNode* actor, moviePtrNode* actorMoviePtr) {
	
	// Prepend the movie pointer to the list
	actorMoviePtr->nextMoviePtr = actor->movieList;
	
	// move the actor movieList pointer to point to the actorMoviePtr node
	actor->movieList = actorMoviePtr;
}

/*
 * freeMovieLL(headMovie) -- Takes in a movieNode pointer 'headMovie'. Function
 * goes through and frees up the memory that the movie struct Linked List holds.
 * Function does not return. Function is called in the freeBaconGraph function.
 */
static void freeMovieLL(movieNode* headMovie) {
	
	movieNode* currMovie = headMovie; // set the current node to the head of LL
	
	// Loop over the movie Linked List
	while (currMovie != NULL) {
		
		// Save the pointer to the next movie before freeing
		movieNode* nextMovieNode = currMovie->nextMovieNode;
		free(currMovie->title); // Free the title of the movie
		
		// Free the castList
		castPtrNode* currCastMember = currMovie->castList;
		while (currCastMember != NULL) {
			
			// save the next cast member before freeing
			castPtrNode* nextCastMember = currCastMember->nextCastNode;
			free(currCastMember); // Free the current cast member
			
			currCastMember = nextCastMember;
		}
		
		free(currMovie); // free the current movie node
		
		currMovie = nextMovieNode;
	}
}

/*
 * freeActorLL(headActor) -- Takes in a actorNode pointer 'headActor'. Function
 * goes through and frees up the memory that the actor struct Linked List holds.
 * Function does not return. Function is called in the freeBaconGraph function.
 */
static void freeActorLL(actorNode* headActor) {
	
	actorNode* currActor = headActor; // set the current node to the head of LL
	
	// Loop over the actor Linked List
	while (currActor != NULL) {
		
		// Save the pointer to the next actor before freeing
		actorNode* nextActorNode = currActor->nextActor;
		free(currActor->name); // Free the actors name
		
		// Free the actors movie list
		moviePtrNode* currMoviePtrNode = currActor->movieList;
		while (currMoviePtrNode != NULL) {
			
			// save the next movie ptr node before freeing
			moviePtrNode* savedNextPtr = currMoviePtrNode->nextMoviePtr;
			free(currMoviePtrNode); // free the movie ptr node
			
			currMoviePtrNode = savedNextPtr;
		}
		
		free(currActor); // Free the current actor node
		
		currActor = nextActorNode;
	}
}

/*
 * freeBaconGraph(headMovie, headActor) -- Takes in a movieNode pointer
 * 'headMovie' and a actorNode pointer 'headActor'. Function calls the
 * freeMovieLL and freeActorLL functions to free the movie and actor Linked
 * List memory. Function does not return.
 */
void freeBaconGraph(movieNode* headMovie, actorNode* headActor) {
	freeMovieLL(headMovie); // free the movie LL
	freeActorLL(headActor); // free the actor LL
}

/*
 * BFS(startActor, targetActor) -- Takes in an two actorNode pointers
 * 'startActor' and 'targetActor'. The function performs Breadth First Search
 * to find a path from the 'startActor' to the 'targetActor' node. Node's are
 * the actors and the edges are the movies between the actors. The function also
 * saves the parent actor of the current node and the movie that lead to the
 * current node within the current node. This helps when the -l option is
 * inputted and the user wants the path from the inputted actor to Kevin Bacon.
 * The function returns an integer of the number of edges from the 'startActor'
 * to the 'targetActor'. Function returns -1 when there is no path between the
 * 'startActor' and the 'targetActor'.
 */
int BFS(actorNode* startActor, actorNode* targetActor) {
	
	// When the startActor is the target Actor
	if (startActor == targetActor) {
		return 0;
	}
	
	startActor->isQueued = true; // mark the start actor as queued
	startActor->level = 0; // Set the level of start actor to 0
	enqueue(startActor); // Add the start actor to the queue
	
	// Loop while the Queue is not empty
	while (!isQueueEmpty()) {
		actorNode* recentDeqActor = dequeue(); // Dequeue the start of the queue
		int currentLevel = recentDeqActor->level; // curr level of the deq node
		
		// Loop through all of the actor's movies
		moviePtrNode* currMoviePtr = recentDeqActor->movieList;
		while (currMoviePtr != NULL) {
			movieNode* movie = currMoviePtr->moviePtr; // Get the movie
			
			// Loop over the cast list for that movie
			castPtrNode* currCastMemberPtr = movie->castList;
			while (currCastMemberPtr != NULL) {
				
				// retrieve the actor from the cast list
				actorNode* actor = currCastMemberPtr->actorPtr;		
				
				if (actor == targetActor) {
					
					// Set the actor's parent actor and movie members
					actor->parentActorPtr = recentDeqActor;
					actor->parentMoviePtr = movie;
					
					clearQueue(); // clear the queue before exiting
					return currentLevel + 1; // if found advance the level once
				}
				
				// When the actor has not been in the queue
				if (!actor->isQueued) {
					actor->isQueued = true;
					actor->level = currentLevel + 1;
					
					// Set the actor's parent actor and movie members
					actor->parentActorPtr = recentDeqActor;
					actor->parentMoviePtr = movie;
					
					enqueue(actor);
					
				}
				// Move to next actor in the cast list
				currCastMemberPtr = currCastMemberPtr->nextCastNode;
			}
			
			// Move to the next movie in the current deq actors list
			currMoviePtr = currMoviePtr->nextMoviePtr;
		}
	}
	return -1; // When there is no path from Kevin Bacon to input actor
}

/*
 * performMinusLOption(inputActor) -- Takes in an actorNode pointer
 * 'inputActor'. Function prints the path from the 'inputActor' to Kevin Bacon.
 * The node's are actors and the edges are the movies connecting each actor.
 * Function assumes you have already performed BFS and have not resetActorNodes
 * and that there is a path from 'inputActor' to Kevin Bacon. Function does not
 * return.
 */
void performMinusLOption(actorNode* inputActor) {
		
	printf("%s\n", inputActor->name); // Print the inputActor's name
	actorNode* currActor = inputActor;
	
	// Loop through parent nodes till one is NULL meaning its Kevin Bacon
	while (currActor->parentActorPtr != NULL) {
		
		// Retrieve the parent movie and actor name from the current actor
		char* parentMovieTitle = currActor->parentMoviePtr->title;
		char* parentActorName = currActor->parentActorPtr->name;
	
		printf("was in %s with\n", parentMovieTitle);
		printf("%s\n", parentActorName);
		
		currActor = currActor->parentActorPtr; // move to the parent actor
	}
}

/* 
 * resestActorNodes(headActor) -- Takes in an actorNode pointer 'headActor'.
 * Function loops through the Linked List of actors and resets the
 * parentActorPtr, parentMoviePtr, isQueued and level members of the actorNode
 * struct. Function is used to resert all actors after BFS. Function does not
 * return.
 */
void resetActorNodes(actorNode* headActor) {
	
	actorNode* currActor = headActor;
	
	// Loop over the actor nodes
	while (currActor != NULL) {
		
		// Reset all of these members
		currActor->parentActorPtr = NULL;
		currActor->parentMoviePtr = NULL;
		currActor->isQueued = false;
		currActor->level = 0;
	
		currActor = currActor->nextActor; // advance to the next actor
	}	
}
