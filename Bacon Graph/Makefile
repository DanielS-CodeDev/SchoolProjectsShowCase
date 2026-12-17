bacon : baconGraph.o processData.o queue.o
	gcc baconGraph.o processData.o queue.o -o bacon
	
baconGraph.o : baconGraph.c baconGraph.h queue.h
	gcc -Wall -g -c baconGraph.c
	
queue.o : queue.c queue.h baconGraph.h
	gcc -Wall -g -c queue.c
	
processData.o : processData.c baconGraph.h
	gcc -Wall -g -c processData.c
	
.PHONY: clean
clean:
	rm -f *.o bacon
