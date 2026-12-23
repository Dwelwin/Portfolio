# Creating a dialogue graph from a file

This project is a little proof of consept I started to fiddle around with for a game project I'm a part of. In the end I had to step away from implementing the system myself due to school and work, but I still think the core idea is solid enough to be displayed here.

## The motivating problem
Firstly, our game is going to have so much dialogue, that implementing all of it by hand is not going to be feasible.
Secondly, our writer is not a techical person. Any working solution will have to be simple enough for anyone to use.


## The solution
To address these constraints, I setteled on a two part solution. Store dialogues as graphs, and create separate GUI program to view and edit those graphs.
This file is the first part and if I ever have spare time, I will practise the use of QT creators GUI library by creating the editing software.
As it stands the program is completely usable for creating dialogue trees. It's just that the editing the tree manually can get a little confusing.

This program reads a csv file and creates a graph from it connecting lines to each other via pointers. This way we only have to keep track of the starting branch. Every other branch can then be found just by following the pointer trail. A branch contains the text that would be displayed to the player, choice text for the different choices the player can make, numerical effect those choices would have on the relationship score of the character and pointers to the branches those choices would lead. This information is contained in a single object, so that creating an UI widget can be done easily.

The file format is:

BranchName;TextCharacterSays;NextBranchName_ChoiceText_RelationShipEffect

Main parts are separated by ';' and information within those is separated by '_'
After the first two main parts, there can be as many choices as you want

The graph is created in two passes. In the first pass branch objects with their character text are created line by line and pointers to those objects are stored in a map using their BranchName as a key.
Now that we have pointers to all the branches, we once again go through the file, and this time extract all the choices leading FROM the branch to other branches. We can get those branch objects from our map, so we create a struct containing the pointer, the text and the relationship effect and store that in a vector.



## Here's a screenshot from a test dialogue created from the file "marttiHash.txt"

![alt text](https://github.com/Dwelwin/Portfolio/blob/main/dialogue_graph_from_file/Example_dialogue.PNG "Command line doesn't like the letters Ä and Ö")



## How to run
1. Download this folder 
2. Make sure you have some compiler installed, that can compile C++ files. This example uses GNU compiler
3. Navigate to the folder using command line and run the command: g++ main.cpp dialogue_branch.cpp -o test.exe
4. Run the test.exe file

TODO:
Change the order of line parts, so that the lines are as readable as possible.
Separate getting the input from user from the branches themselves.
Try to figure out how to create the branch objects in a single pass.