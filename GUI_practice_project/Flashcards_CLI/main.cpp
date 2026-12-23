/*
#############################################################################
# COMP.CS.115 Ohjelmointi 3: Rajapinnat / Programming 3: Interfaces         #
# Project: Opettelukortit / Flashcards                                      #
#############################################################################
*
* Provide starting comment here including the following:
*
# Author information:
# Juho Nissinen
# 152171214
# e6jnissi
# juho.nissinen@tuni.fi
*
* Notes on the implementation choices:
* I chose unordered_map for storing card information, since we need quick
* access with key, but their internal order doesn't matter.
* I chose to store those cards in a vector of pointers, since I need to be
* able to print them in the order they were added.
* Those decks are stored in a map where deck name is the key, since we need
* to be able to print decks in alphabetical order and map does that by default
*
* Other than that implamentation choices were limited, since all the methods
* were there just waiting to be implamented.
*
*
*
* Additional notes:
*
* No Ai used
*
*/

#include "cli.hh"

#include <iostream>

using namespace std;

int main()
{
    cout << "[Flashcards]" << endl << endl;

    shared_ptr<Cli> cli = make_shared<Cli>();
    if ( not cli->run_program() )
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
