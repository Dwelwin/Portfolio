/*
#############################################################################
# COMP.CS.115 Ohjelmointi 3: Rajapinnat / Programming 3: Interfaces         #
# Project: Opettelukortit / Flashcards                                      #
# File: deck.cpp                                                            #
# Description: Implements the Deck class functionality.                     #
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

#include "deck.hh"

#include <iostream>

const string NO_CARDS = "No cards have been added.";

Deck::Deck(string deck_name, const Fields& fields) :
    name_(deck_name), deck_fields_(make_shared<Fields>(fields))
{

}

Deck::~Deck()
{

}

bool Deck::add_card(const Fields &card_fields, const Fields &definitions)
{
    //return false if two fields are not the same size
    if (card_fields.size() != definitions.size()){
        return false;
    }
    shared_ptr<Card> new_card = make_shared<Card>();
    new_card->add_new_definitions(card_fields, definitions);

    cards_.push_back(new_card);

    return true;
}

bool Deck::add_card(shared_ptr<Card> card)
{
    //If the cad we want to add doesn't have the same fields
    //as the deck, we can return false
    if(!card->has_fields(*deck_fields_)){
        return false;
    }

    //If we find a card with the same ID already in deck
    //we can return true, but not add second copy
    for (shared_ptr<Card> c : cards_){
        if (c == card){
            return true;
        }
    }
    cards_.push_back(card);
    return true;

}

bool Deck::copy_cards(shared_ptr<Deck> destination)
{
    for (shared_ptr<Card> c : cards_){
        if(!destination->add_card(c)){
            return false;
        }

    }
    return true;

}

shared_ptr<Card> Deck::get_next_study_card(unsigned int& cards_studied)
{
    if(cards_studied >= get_deck_size()){
        return nullptr;
    }

    shared_ptr<Card> study_card = cards_[cards_studied];
    cards_studied ++;

    return study_card;



}

bool Deck::print_deck(const Fields &requested_fields)
{
    for (shared_ptr<Card> c : cards_){
        if(c->print_card(requested_fields)){
            continue;
        } else {
            return false;
        }
    }

    return true;

}

shared_ptr<Fields> Deck::get_fields()
{
    return deck_fields_;

}

size_t Deck::get_deck_size()
{
    return cards_.size();
}


