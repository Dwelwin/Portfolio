#include "cardvisuals.hh"
#include <QDebug>
#include <QStatusBar>
#include "utils.hh"


CardVisuals::CardVisuals(QWidget *parent, shared_ptr<Deck> deck = nullptr, std::vector<QCheckBox*> toHide = {})
    : QWidget{parent}, deck_(deck), hideCheckBoxes_(toHide)
{

    deckSize_ = deck_->get_deck_size();
    currentCard_ = 0;

    setLayout();

    //Given that the fields cannot change before we create new instans of cardvisuals
    //we can set up the fields here
    setFieldsAndDefinations();

    //If we have more than one card, set up first card
    if (deckSize_ > 0){
        updateDefinations();
    }

}

CardVisuals::~CardVisuals()
{
}

void CardVisuals::setLayout()
{
    //Card layout consist of three vertical boxes

    QHBoxLayout *cardLayout = new QHBoxLayout(this);
    QVBoxLayout *leftpanel = new QVBoxLayout();
    QVBoxLayout *middlepanel = new QVBoxLayout();
    QVBoxLayout *rightpanel = new QVBoxLayout();

    leftpanel->addStretch();
    middlepanel->insertStretch(0);
    rightpanel->addStretch();


    //Counter on top left corner indicating which card we are on
    //Set to 0/0 if no cards yet
    if (deckSize_ != 0){
        cardCounter = new QLabel(QString::number(currentCard_+1) +"/"+ QString::number(deckSize_));
    } else{
        cardCounter = new QLabel("0/0");
    }

    leftpanel->addWidget(cardCounter);

    //Field to input text
    newFields = new QLineEdit();
    leftpanel->addWidget(newFields);

    //button to make text above into card
    addCardButton = new QPushButton("Add");

    connect(addCardButton, &QPushButton::clicked,
            this, &CardVisuals::addCard);

    leftpanel->addWidget(addCardButton);

    //Button to move to the previous card
    arrowLeftButton = new QPushButton("<-");

    connect(arrowLeftButton, &QPushButton::clicked,
            this, &CardVisuals::previousCard);

    leftpanel->addWidget(arrowLeftButton);

    //Center piece that will host all the fields and definations
    centerContentLayout = new QGridLayout();
    middlepanel->addLayout(centerContentLayout);
    //Show button to reveal definitons that are suppose to be hidden
    showButton = new QPushButton("Show");

    connect(showButton, &QPushButton::clicked,
            this, &CardVisuals::showHidden);
    middlepanel->addWidget(showButton);

    //Button to del the card
    delCardButton = new QPushButton("Del");

    connect(delCardButton, &QPushButton::clicked,
            this, &CardVisuals::delCard);
    rightpanel->addWidget(delCardButton);

    //Button to move to the next card
    arrowRightButton = new QPushButton("->");

    connect(arrowRightButton, &QPushButton::clicked,
            this, &CardVisuals::nextCard);

    rightpanel->addWidget(arrowRightButton);

    //Add panels to fulllayout
    cardLayout->addLayout(leftpanel,0);
    cardLayout->addLayout(middlepanel,1);
    cardLayout->addLayout(rightpanel,0);
}

void CardVisuals::nextCard()
{
    //Dont move if no cards
    if (deckSize_ <= 0){
        return;
    }
    currentCard_ += 1;

    if (currentCard_ >= int(deckSize_)){
        currentCard_ = 0;
    }
    cardCounter->setText(QString::number(currentCard_+1) +"/"+ QString::number(deckSize_));
    updateDefinations();
}

void CardVisuals::previousCard()
{
    //Dont move if no cards
    if (deckSize_ <= 0){
        return;
    }
    currentCard_ -= 1;

    if (currentCard_ < 0){
        currentCard_ = deckSize_-1;
    }

    cardCounter->setText(QString::number(currentCard_+1) +"/"+ QString::number(deckSize_));
    updateDefinations();

}

void CardVisuals::showHidden()
{
    for (QLabel* definition: definitions_){
        definition->show();
    }

}

void CardVisuals::delCard()
{

    if(deckSize_ <= 0){
        return;
    }

    unsigned int deleteCardId = deck_->get_next_card(currentCard_)->get_id();
    deckSize_ -= 1;
    currentCard_ -= 1;

    //Make sure that current card cant go belove 0, so update doesnt crash when looking up
    //card at index -1

    if (currentCard_ < 0){
        currentCard_ = 0;
    }

    if(deckSize_ == 0){
        cardCounter->setText("0/0");
    } else {
        cardCounter->setText(QString::number(currentCard_+1) +"/"+ QString::number(deckSize_));
    }

    deck_->remove_card(deleteCardId);

    updateDefinations();

}

void CardVisuals::addCard()
{
    //If we had and empty deck, we want to move to the now first card
    bool empty = false;
    if (int(deckSize_) == 0){
        empty = true;
    }

    std::string input = newFields->text().toStdString();
    newFields->clear();

    std::vector<std::string> definitions = split(input, ' ');

    if(deck_->add_card(*deck_->get_fields(), definitions)){
        deckSize_ += 1;
        cardCounter->setText(QString::number(currentCard_+1) +"/"+ QString::number(deckSize_));
        if (empty){
            updateDefinations();
        }
    }



}


void CardVisuals::setFieldsAndDefinations()
{
    //Set field names on the column 0 and definitions on column 1
    int row = 0;
    for(std::string field : *deck_->get_fields()){
        QLabel *fieldLabel = new QLabel(QString::fromStdString(field));
        centerContentLayout->addWidget(fieldLabel,row,0);
        fields_.append(fieldLabel);

        QLabel *defiationLabel = new QLabel(QString::fromStdString(""));
        centerContentLayout->addWidget(defiationLabel,row,1);
        definitions_.append(defiationLabel);
        row += 1;

    }
}

void CardVisuals::updateDefinations()
{

    //If there are no cards, reset all labels to ""
    if (deckSize_ <= 0){
        for (int i = 0; i < fields_.size(); i++){
            definitions_[i]->setText("");
        }
    //Otherwise get current cards definitions and set them to match correct fields
    } else {
        std::vector<std::string> definations;
        std::vector<std::string> fields = *deck_->get_fields();

        deck_->get_next_card(currentCard_)->get_definitions(fields, definations);

        int labelCount = 0;
        for (std::string defination : definations){

            definitions_[labelCount]->setText(QString::fromStdString(defination));
            if (hideCheckBoxes_[labelCount]->isChecked()){
                definitions_[labelCount]->hide();
            }
            labelCount += 1;
        }
    }

}


