/*
#############################################################################
# COMP.CS.115 Ohjelmointi 3: Rajapinnat / Programming 3: Interfaces         #
# Project: Opettelukortit / Flashcards                                      #
# File: deckmanager.cpp                                                     #
# Description: Implements DeckManager functionality.                        #
#                                                                           #
# Notes:                                                                    #
#                                                                           #
# Author information:                                                       #
# Juho Nissinen                                                             #
# 152171214                                                                 #
# e6jnissi                                                                  #
# juho.nissinen@tuni.fi                                                     #
#                                                                           #
#############################################################################
*/

#include "deckmanager.hh"
#include "utils.hh"
#include <algorithm>
#include <iostream>
#include <iomanip>

const string PROMPT_FIELDS_PRINT = "Choose fields to print: ";
const string PROMPT_FIELDS_ANSWER = "Choose fields to answer: ";
const string PROMPT_TYPE_FIELDS = "Type all fields separated with spaces: ";
const string PROMPT_TYPE_DEFINITIONS = "Type all definitions line by line: ";

const string NO_DECKS = "No decks have been added.";
const string NO_CARDS = "No cards have been added.";

const string MESSAGE_STUDY_PROMPTS = "Prompts shown in: ";
const string MESSAGE_STUDY_ANSWERS = "Type answers in: ";
const string MESSAGE_STUDY_RESULT = "Final result of the study session: ";

const string FIELDS_PROMPT = "FIELDS> ";

DeckManager::DeckManager() {}

DeckManager::~DeckManager() {}

void DeckManager::print_decks() const
{
    if(decks_.size() == 0){
        cout<<"No decks have been added."<<endl;
        return;
    }

    for (auto i : decks_){
        cout<<"- "<<i.first<<" ("<<i.second->get_deck_size()<<" cards)"<<endl;
    }

}

shared_ptr<Deck> DeckManager::add_deck(string deck_name)
{

    cout<<"Type all fields separated with spaces:";
    cout << endl << FIELDS_PROMPT;

    string input = "";
    getline(cin, input);


    //Cant have a deck with no fields, so return nullptr if no fields given
    if (input == ""){
        return nullptr;
    }

    Fields field_names = split(input, ' ');

    return add_deck(deck_name, field_names);

}

shared_ptr<Deck> DeckManager::add_deck(string deck_name,
                                       const Fields &field_types)
{
    //check if a deck with the given name already exists
    if (decks_.find(deck_name) != decks_.end()){
        return nullptr;
    }

    shared_ptr<Deck> new_deck = make_shared<Deck>(deck_name, field_types);

    decks_[deck_name] = new_deck;
    return new_deck;

}

bool DeckManager::add_card(string deck_name)
{
    if (!deck_exists(deck_name)){
        return false;
    }

    Fields decks_fields = *decks_.at(deck_name)->get_fields();

    //users inputs
    Fields definitions = {};
    cout<<"Type all definitions line by line:"<<endl;

    for (string f : decks_fields){
        string input = "";

        cout<<f<<": ";
        getline(cin, input);

        definitions.push_back(input);

    }

    cout<<endl;
    //return true if add card succesful
    if(decks_.at(deck_name)->add_card(decks_fields, definitions)){
        return true;
    }

    return false;

}

void DeckManager::overview(const string& deck_name)
{

    if (decks_.at(deck_name)->get_deck_size() == 0){
        cout<<"No cards have been added."<<endl;
        return;
    }

    string prompt = "Choose fields to print:";
    Fields input_fields = {};
    Fields deck_fields = *get_deck_fields(deck_name);

    ask_fields(deck_name,prompt,input_fields);

    //Check there is no funny business going on in the input fields
    if (input_fields.size() > deck_fields.size() or int(input_fields.size())< 0){
        cout<<"Error: Incorrect field information."<<endl;
        return;
    }

    for (string f : input_fields){
        if (find(deck_fields.begin(), deck_fields.end(), f) == deck_fields.end()){
            cout<<"Error: Incorrect field information."<<endl;
            return;
        }
    }

    cout<<deck_name<<" ("<<decks_.at(deck_name)->get_deck_size()<<" cards)"<<endl;
    cout<<endl;
    cout<<"  |";
    for (string f : input_fields){
        cout<<" "<<f<<" |";
    }
    cout<<endl;

    decks_.at(deck_name)->print_deck(input_fields);


}

bool DeckManager::copy(string source_deck_name,
                       string destination_deck_name)
{
    //Check all the reasons why the copy couldn't be done
    if (!deck_exists(source_deck_name)){
        return false;
    }
    //since we now know source exists, check if destination exists
    //and if it does check if they have the same fields
    if(deck_exists(destination_deck_name)){
        if(!fields_match(*decks_.at(source_deck_name)->get_fields(),*decks_.at(destination_deck_name)->get_fields())){
            return false;
        }
        //If we get to here, it means the destinaton deck doesn't exist, so
        //lets create it
    } else{
        add_deck(destination_deck_name,*decks_.at(source_deck_name)->get_fields());
    }

    //Now we can be sure there are two decks with the same fields
    //copy cards returns true if succesful, so we can just return it here

    return(decks_.at(source_deck_name)->copy_cards(decks_.at(destination_deck_name)));


}

bool DeckManager::run_study(const string &deck_name)
{

    shared_ptr<Deck> this_deck = decks_.at(deck_name);
    Fields deck_fields = *this_deck->get_fields();

    Fields prompt_fields = {};
    ask_fields(deck_name,PROMPT_FIELDS_PRINT,prompt_fields, false);

    Fields answer_fields = {};
    ask_fields(deck_name,PROMPT_FIELDS_ANSWER,answer_fields, false);

    //check if fields are valid
    if(!fields_overlap(deck_fields, prompt_fields)){
        return false;
    }

    if(!fields_overlap(deck_fields, answer_fields)){
        return false;
    }


    //For printing all the fields without the last space
    //we add all the fields into one string and cut out
    //the last one
    string prompt_print = "";
    string answer_print = "";

    for (string f : prompt_fields){
        prompt_print += f + " ";
    }
    prompt_print.erase(prompt_print.size()-1, 1);

    for (string f : answer_fields){
        answer_print += f + " ";
    }
    answer_print.erase(answer_print.size()-1, 1);

    cout<<"Study "<<this_deck->get_deck_size()<<" cards"<<endl;
    cout<<MESSAGE_STUDY_PROMPTS<<prompt_print<<endl;
    cout<<MESSAGE_STUDY_ANSWERS<<answer_print<<endl;
    cout<<endl;

    double score = 0;
    unsigned int card_index = 0;
    for (int i = 0; i < int(this_deck->get_deck_size()); i++){
        shared_ptr<Card> study_card = this_deck->get_next_study_card(card_index);

        //get definitions for questions
        Fields questions = {};
        study_card->get_definitions(prompt_fields, questions);

        //temp string so we can trim the last / out of it before printing
        string print_questions = "";

        for (string f : questions){
            print_questions += f + "/";
        }
        //remove the last char
        print_questions.erase(print_questions.size()-1, 1);
        cout<<print_questions<<": ";
        //get answers
        string input = "";
        getline(cin, input);

        Fields answers = split(input, ' ');

        score += study_card->check_answers(answer_fields, answers);
    }
    cout<<endl;

    cout<<MESSAGE_STUDY_RESULT<<fixed << setprecision(2) << (score/this_deck->get_deck_size()*100) <<"%"<<endl;

    return true;

}

bool DeckManager::deck_exists(const string &deck_name) const
{
    if (decks_.find(deck_name) == decks_.end()){
        return false;
    }

    return true;

}


shared_ptr<Fields> DeckManager::get_deck_fields(const string &deck_name) const
{
    if (decks_.find(deck_name) == decks_.end()){
        return nullptr;
    }

    return decks_.at(deck_name)->get_fields();

}

void DeckManager::ask_fields(const string& deck_name,
                             const string& prompt_message,
                             Fields& input_fields,
                             bool allow_all) const
{
    if ( not deck_exists(deck_name) )
    {
        return;
    }

    shared_ptr<Fields> deck_fields = get_deck_fields(deck_name);

    cout << prompt_message << endl;

    for (const string& field : *deck_fields)
    {
        cout << field << " ";
    }

    if (allow_all)
    {
        cout << "or all";
    }

    cout << endl << FIELDS_PROMPT;

    string input = "";
    getline(cin, input);

    cout << endl;

    input_fields = split(input, ' ');

    if (allow_all and input_fields.size() == 1 and input_fields.at(0) == "all")
    {
        input_fields = *deck_fields;
    }
}

