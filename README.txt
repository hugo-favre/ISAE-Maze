INTRODUCTION:
Here are some additional informations to the already existing commentaries on the code. The project has been virtually entirely done on my personnal computer, all test files and generating files compile using the -std=c99 -Wall commands and show no errors on valgrind (to my knowledge). I have to thank Camille COQUAND for his help during the project and Christophe GARION for solving some git issues I had at the end.

OPTIMIZATION OF THE MAZE GENERATOR:
Both solutions are using the prim algorithm, the main difference being the way the node with the cheapest cost is depiled from the pile. For the "naive" implementation, every node's current cost is overlooked, which gives this operation a cost of O(n); for the binary heap implementation, well the heap is a binary one so this operation has a cost of O(log2(n)). Here is some Data I've collected implementing a test-final-complexity function (function launched on my personal computer, using a Intel I5-12500H):

MAP				        TIME(S) FOR THE NAIVE ALGORITHM 		TIME(S) FOR THE BH ALGORITHM
map_2_3_42.txt   			0.000002  				        0.000003 
map_4_5_76.txt				0.000004				        0.000008
map_10_8_42.txt				0.000024				      	0.000048
map_100_100_42.txt			0.184416				   	0.008454
map_200_200_42.txt			3.182282				     	0.041180
map_400_400_42.txt			53.851868				       	0.203968


EXECUTING EXPLANATION:
The excecuting rules are quite obvious, whether they are detailed in the commentaries of the file or by looking at the arguments (or the 
absence of it) of a function. 
Most tests dont need an argument when you try to execute them. Nevertheless, test-loader has to take one in order to verify we can load every map, app-generate-maze and app-generate-maze-bh aswell because, well thats the entire objective of the project.
I have programmed some optionnal tests just to help me check my functions, like test-binary or test-final complexity to obtain the values up there. You can compile all other tests and launch the non-app ones with the rules --make compile-all and --make launch-tests using assert functionalities.
Here are some examples on how to use test-loader, app-generate-maze or app-generate-maze-bh :

make test-loader
./test loader ./data/map_10_8_76.txt

make app-generate-maze
./app-generate-maze ./data/map_10_8_76.txt data-1.pbm

make app-generate-maze-bh
./app-generate-maze-bh ./data/map_10_8_76.txt data-2.pbm

MORE:
Some structures and functions were implemented while not "needed" as presented in the project sheet, but I felt more comfortable implementing the structure this way, especially in the heap.c file. 
I have tried to start implementing Prim's algorithm using fibonacci heaps, but I've encountered some problems when trying to code extract-min and decrease-node. Nonetheless, the code can still be looked at in the srcc, include and tests files if you want to.

Thank you for reading me.

