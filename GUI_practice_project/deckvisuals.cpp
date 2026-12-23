#include "deckvisuals.hh"
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QDebug>

DeckVisuals::DeckVisuals(QWidget *parent, QString deckName, QString cardsInDeck)
    :  QWidget(parent), deckName_(deckName), numOfCards_(cardsInDeck)
{
    QHBoxLayout *layout = new QHBoxLayout(this);

    openDeckButton = new QPushButton(deckName_);
    cardsInDeckLabel_ = new QLabel(numOfCards_);
    deleteDeckButton_ = new QPushButton("Delete");

    layout->addWidget(openDeckButton);
    layout->addWidget(cardsInDeckLabel_);
    layout->addWidget(deleteDeckButton_);

    connect(deleteDeckButton_, &QPushButton::clicked,
            this, &DeckVisuals::delClicked);

    connect(openDeckButton, &QPushButton::clicked,
            this, &DeckVisuals::openClicked);
}

DeckVisuals::~DeckVisuals()
{
}

void DeckVisuals::delClicked()
{
    emit delDeck(deckName_);
}

void DeckVisuals::openClicked(){
    emit openDeck(deckName_);
}
