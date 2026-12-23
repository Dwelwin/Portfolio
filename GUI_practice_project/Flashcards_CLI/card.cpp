/*
#############################################################################
# COMP.CS.115 Ohjelmointi 3: Rajapinnat / Programming 3: Interfaces         #
# Project: Opettelukortit / Flashcards                                      #
# File: card.cpp                                                            #
# Description: Implements Card class functionality.                         #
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

#include "card.hh"
#include <iostream>

unsigned int Card::NEXT_ID = 1;

Card::Card() :
    ID_(NEXT_ID++)
{

}

Card::~Card()
{

}

bool Card::add_new_definitions(const Fields &field_types,
                               const Fields &definitions)
{
    //return false if field_types and definitions are not the same size
    if (field_types.size() != definitions.size()){
        return false;
    }

    //since we have made sure both vectors are the same size, loop through them
    //and add them to our unordered_map. This will overide any existing information
    // with the given key

    for (size_t i = 0; i < field_types.size(); i++){
        information_[field_types[i]] = definitions[i];
    }

    return true;

}

bool Card::has_fields(const Fields &fields) const
{
    //check if given string is a key in information_. If we get to end it is not present
    //and we can return false
    for (size_t i = 0; i < fields.size(); i++){
        if (information_.find(fields[i]) == information_.end()){
            return false;
        }
    }

    //information_ has all the fields if we got this far

    return true;
}

bool Card::get_definitions(const Fields &requested_fields,
                           Fields &return_definitions)
{
    if (!has_fields(requested_fields)){
        return false;
    }

    for (size_t i = 0; i < requested_fields.size(); i++){
        return_definitions.push_back(information_.at(requested_fields[i]));
    }

    return true;


}

double Card::check_answers(const Fields& answer_fields,
                           const Fields& answers) const
{
    //Because user can input x number of answers I rule that if there are
    //not the same amount of answers as there were questions they get 0 points

    if (answer_fields.size() != answers.size()){
        return 0;
    }

    int score = 0;
    for (int i = 0; i < int(answer_fields.size()); i++){


        if (answers[i] == information_.at(answer_fields[i])){
            score ++;
        }
    }


    return double(score)/double(answers.size());
}

bool Card::print_card(const Fields& print_fields) const
{

    if (!has_fields(print_fields)){
        return false;
    }
    // this is what we want it to look like
    // ID | first field | second field |
    cout<<ID_<<" |";
    for (size_t i = 0; i < print_fields.size(); i++){
        cout<<" "<<information_.at(print_fields[i])<<" |";
    }
    cout<<endl;

    return true;

}

bool Card::operator==(const Card &other) const
{
    return ID_ == other.ID_;
}

