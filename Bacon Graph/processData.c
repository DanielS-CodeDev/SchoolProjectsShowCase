/*
 * File: processData.c
 * Author: Daniel Shapiro
 * Purpose: Reads in a file from the command line arguments and generates a
 * baconGraph by using functions from baconGraph.c. It then takes in input from
 * stdin of actor names and performs Breadth First search searching and creating
 * the bacon score from that inputted actor to Kevin Bacon. If the user includes
 * the -l option in the command line arguments anywhere. After the bacon score
 * is printed to stdout then the path from the inputted actor to Kevin Bacon is
 * printed to stdout. The program assumes that the movies in the input file are
 * unique and that the file is proper format. User input is also case sensitive.
 */

#include "baconGraph.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

/*
 * removeNewLineChar(line) -- Takes in a character pointer 'line'. Function
 * loops over the line and once it reaches the newline character it replaces
 * it with the NULL character. Function assumes that 'line' is a single line
 * that contains only one '\n' character. Function does not return it
 * manipulates the character array.
 */
void removeNewLineChar(char* line) {
	
	// Loop over the full line
	for (int i = 0; line[i] != '\0'; ++i) {
		
		// If the character is newline replace it with NULL char
		if (line[i] == '\n') {
			line[i] = '\0';
			break;
		}
	}
}

/*
 * printMovieLL(headMovie) -- Takes in a movieNode pointer 'headMovie'. Function
 * prints the movie title and the actors that are in that movie. This function
 * is used for testing. Function does not return.
 */
void printMovieLL(movieNode* headMovie) {
	
	printf("\n--------------------------------------\n");
	movieNode* currMovie = headMovie;
	
	// Loop through the movie LL
	while (currMovie != NULL) {
		
		// Print the movie title
		printf("Movie: '%s'\n", currMovie->title);
		
		// Loop through the cast list
		printf("Cast List:\n");
		castPtrNode* currCastMember = currMovie->castList;
		while (currCastMember != NULL) {
			
			// Print the actors name
			printf("\t%s\n", currCastMember->actorPtr->name);
			currCastMember = currCastMember->nextCastNode;
		}
		currMovie = currMovie->nextMovieNode;
	}
}

/*
 * printActorLL(headActor) -- Takes in a actorNode pointer 'headActor'. Function
 * prints the actors name and the movies the actor is in. This function is used
 * for testing. Function does not return.
 */
void printActorLL(actorNode* headActor) {
	
	printf("\n--------------------------------------\n"); 
	actorNode* currActor = headActor;
	
	// Loop through the actor LL
	while (currActor != NULL) {
		
		// Print the actors name
		printf("\nActor: '%s'\n", currActor->name);

		// Loop through the actor movie list
		printf("Movie List:\n");
		moviePtrNode* currMoviePtr = currActor->movieList;
		while (currMoviePtr != NULL) {
			
			// Print the movie title
			printf("\t%s\n", currMoviePtr->moviePtr->title);
			currMoviePtr = currMoviePtr->nextMoviePtr;
		}
		currActor = currActor->nextActor;
	}
}

/*
 * createBaconGraph(headMovie, headActor, stream) -- Takes in a movieNode
 * pointer pointer 'headMovie', actorNode pointer pointer 'headActor' and a
 * FILE pointer 'stream'. Function loops through the movie file assuming
 * perferct file format. For each movie that is recently added to the head of
 * the moveNode Linked List (the latest movie) all the actors listed underneath
 * are added to the movie's cast list. Then that movie is added to the
 * actors moviePtrStruct list. When a node is added to any list it is always
 * prepended to it. The function does not return anything. The function mutates
 * the movieNode pointer and the actorNode pointer.
 */
void createBaconGraph(movieNode** headMovie, actorNode** headActor,
																FILE* stream) {
	char* line = NULL;	size_t size = 0;
	
	// Loop through the movie file assuming perfect format
	while (getline(&line, &size, stream) != EOF) {
		
		char* lineCopy = line; // copy ptr so we can manipulate the pointer
		char labelReadIn[7]; // determine if blank line or label of "Movie:"
		
		// Skip blank lines (that contain all whitespace)
		if (sscanf(lineCopy, "%6s", labelReadIn) == -1) {
			continue; // -1 means it only read in whitespace (EOF)
		}
		
		removeNewLineChar(lineCopy); // Strip the '\n' character
		
		// -- Movie Section --
		if (strcmp(labelReadIn, "Movie:") == 0) {

			// It is guaranteed that a single space follows "Movie:"
			lineCopy += 7; // Advance pointer to move beyond the label
			
			// Add (prepend) the new movie to the headMovie LL
			*headMovie = addMovieNewMovie(*headMovie, lineCopy);	
		}
		
		// -- Actor section --
		else {

			// Add actor to the actor LL, only adds if it is not in it yet
			*headActor = addActor(*headActor, lineCopy);
			
			// Retrieve the actor node
			actorNode* actor = retrieveActorWithName(*headActor, lineCopy);
			
			// Check to see if actor is already in the movie's cast list
			if (!isActorInCastList(*headMovie, actor)) {
				
				// Add the actor ptr to the movie struct
				addActorToMovie(*headMovie, actor);
				
				// Create the movie node pointer for the actor struct
				moviePtrNode* newMoviePtrNode = createMoviePtrNode(*headMovie);

				// Add the movie to the actor struct
				addMoviePtrToActor(actor, newMoviePtrNode);
			}
		}
	}
	free(line); // free the line since we are done using it
}

/*
 * processUserInput(headActor, isMinusL) -- Takes in an actorNode pointer
 * 'headActor' and a boolean 'isMinusL'. Function loops over stdin reading
 * input lines and performing BFS on the Bacon Graph retrieving that actors
 * bacon score. If 'isMinusL' is true then the path from the inputted actor to
 * Kevin Bacon is printed to stdout. Function returns a boolean, true if there
 * was a non-fatal error when a user inputs an actor that is not in the graph.
 * False otherwise.
 */
bool processUserInput(actorNode* headActor, bool isMinusL) {
	
	char* userInput = NULL; size_t size = 0;
	bool errorSeen = false; // flag: true when nonfatal error, false no error
	actorNode* startActor = retrieveActorWithName(headActor, "Kevin Bacon");
	
	// Loop through STDIN until EOF
	while (getline(&userInput, &size, stdin) != EOF) {
		
		removeNewLineChar(userInput); // Strip the '\n' character
		
		// Find the actor with the userInput
		actorNode* inputActor = retrieveActorWithName(headActor, userInput);
		
		// If the actor is not found state it in stderr and change exit status
		if (inputActor == NULL) {
			fprintf(stderr, "No actor with name %s in list\n", userInput);
			errorSeen = true;
			continue;
		}
		
		// Perform BFS -- starting at Kevin Bacon working to inputActor
		int baconNum = BFS(startActor, inputActor);
		
		if (baconNum != -1) {
			printf("Score: %d\n", baconNum); // Print the score
			
			// If -l print from inputActor to Kein Bacon
			if (isMinusL) {
				performMinusLOption(inputActor);
			}
		}
		
		else {
			printf("Score: No Bacon!\n"); // When baconNum == -1
		}
		
		// Reset the members from the actor struct that was changed in BFS
		resetActorNodes(headActor);
	}
	
	free(userInput); // free userInput when done
	return errorSeen; // return if error seen
}

/*
  * main(argc, argv) -- Takes in an integer 'argc' and a character pointer
  * pointer 'argv'. 'argc' is the size of 'argv'. Returns a integer either 0 if
  * no errors occured and 1 if errors do occured within the program.
  */
int main(int argc, char* argv[]) {
	
	// Number of argc does not matter since we can have many -l
	
	bool isMinusL = false; // Flag: true -l is in cmd flase it is not
	char* filename = NULL; // Pointer to the inputted file name
	
	// Loop over the argv and determine if the -l flag set and get the file name
	for (int i = 1; i < argc; ++i) {
		
		// find -l set flag
		if (strcmp(argv[i], "-l") == 0) {
			isMinusL = true; // set that you found the -l flag
		}
		
		// If we have not found the filename get it
		else if (filename == NULL) {
			filename = argv[i];
		}
		
		// When filename is already set and it is not a -l flag: Fatal Error
		else {
			fprintf(stderr, "Too many data files\n");
			return 1;
		}	
	}
	
	// When no file was given: Fatal error
	if (filename == NULL) {
		fprintf(stderr, "No data file given\n");
		return 1;
	}
	
	// Try and read the file
	FILE* stream = fopen(filename, "r"); // The stream to the opened file
	
	// If stream is NULL, can't open: fatal error
	if (stream == NULL) {
		perror(filename);
		return 1;
	}
	
	// Create the bacon graph (Both movie and actor LL's)
	movieNode* headMovie = NULL; actorNode* headActor = NULL;
	createBaconGraph(&headMovie, &headActor, stream);
	
	// Perform BFS starting from stdin input and possibly do the minus L option
	bool errorSeen = processUserInput(headActor, isMinusL);

	// Close the file and check if it closed correctly
	if (fclose(stream) == EOF) {
		perror("");
		freeBaconGraph(headMovie, headActor); // Free the Bacon Graph
		return 1;
	}
	
	freeBaconGraph(headMovie, headActor); // Free the Bacon Graph
	return errorSeen;
}
