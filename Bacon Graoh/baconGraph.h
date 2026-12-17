/*
 * File: baconGraph.h
 * Author: Daniel Shapiro
 * Purpose: Defines 4 structs: movieStruct, castPtrStruct, actorStruct and
 * moviePtrStruct. It also has functions that are defined in the baconGraph.c
 * program that can be used by other programs.
 */
#include <stdbool.h>

#ifndef BACONGRAPH_H
#define BACONGRAPH_H

/*
 * movieStruct -- Has 3 members: a character pointer 'title', a struct
 * movieStruct pointer 'nextMovieNode' and a struct castPtrStruct pointer
 * 'castList'. Struct represents a single movie. It contains a list of 
 * cast pointer structs 'castList' that will point to the cast that is in this
 * movie, it also holds the 'title' of the movie and the pointer to the next
 * movie node 'nextMovieNode'.
 */
typedef struct movieStruct {
	
	char* title; // Title of the movie
	struct movieStruct* nextMovieNode; // ptr to the next movie struct in LL
	struct castPtrStruct* castList; // ptr to head of cast list within this film
	
} movieNode;

/*
 * castPtrStruct -- Has 2 members: a struct actorStruct pointer 'actorPtr' and
 * a struct castPtrStruct pointer 'nextCastNode'. Struct represents a single
 * node that holds the cast list for a movie struct. 'actorPtr' points to a
 * actorNode and 'nextCastNode' is the next castPtrStruct in the Linked List
 * for the cast.
 */
typedef struct castPtrStruct {
	
	struct actorStruct* actorPtr; // ptr to actor node 
	struct castPtrStruct* nextCastNode; // ptr to next cast node for the movie
	
} castPtrNode;



/*
 * actorStruct -- Has 7 members: character pointer 'name', a struct
 * moviePtrStruct pointer 'movieList', a two struct actorStruct pointer
 * 'nextActor' and parentActorPtr, a struct movieStruct pointer
 * 'parentMoviePtr', a boolean 'isQueued' and a integer 'level'. The struct
 * represents the actor that holds their name, movies they are in and the next
 * actor in the Linked List. It also keeps track of the actor that points to
 * this actor in the bacon graph through the movie as well. It also remembers if
 * it has been queued for BFS and what level of the bacon graph the node is on.
 */
typedef struct actorStruct {
	
	char* name; // name of the actor
	struct moviePtrStruct* movieList; // head ptr to list of movies the actor is in
	struct actorStruct* nextActor; // ptr to the next actor
	
	// Pointer to the actor queued in before this actor that also share a movie
	struct actorStruct* parentActorPtr;
	struct movieStruct* parentMoviePtr;
	bool isQueued; // flag: true if actor was queued, false if it has not been
	int level; // Denotes what level away from start actor is
	
} actorNode;

/*
 * moviePtrStruct -- Has 2 members: a struct movieStruct pointer 'moviePtr' and
 * a struct moviePtrStruct 'nextMoviePtr'. Struct represents the list of movies
 * an actor is in. 'moivePtr' points to the movieNode and the 'nextMoviePtr'
 * points to the next moviePtrStruct in the actors movie Linked List.
 */
typedef struct moviePtrStruct {
	
	struct movieStruct* moviePtr; // ptr to the movie struct 
	struct moviePtrStruct* nextMoviePtr; // pointer to the next movie ptr
	
} moviePtrNode;


movieNode* addMovieNewMovie(movieNode* headMovie, char* title);

actorNode* retrieveActorWithName(actorNode* headActor, char* name);

actorNode* addActor(actorNode* headActor, char* name);

castPtrNode* createCastPointerNode(actorNode* actor);

void addActorToMovie(movieNode* movie, actorNode* actor);

bool isActorInCastList(movieNode* movie, actorNode* actor);

moviePtrNode* createMoviePtrNode(movieNode* movie);

void addMoviePtrToActor(actorNode* actor, moviePtrNode* actorMovie);

void freeBaconGraph(movieNode* headMovie, actorNode* headActor);

int BFS(actorNode* startActor, actorNode* targetActor);

void performMinusLOption(actorNode* inputActor);

void resetActorNodes(actorNode* headActor);

#endif
