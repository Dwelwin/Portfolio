#ifndef CARDVISUALS_HH
#define CARDVISUALS_HH

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <memory>
#include "deck.hh"
#include <QGridLayout>
#include <QBoxLayout>
#include <QLineEdit>

class CardVisuals : public QWidget
{
    Q_OBJECT
public:
    CardVisuals(QWidget *parent,
                shared_ptr<Deck> deck,
                std::vector<QCheckBox*> toHide);
    ~CardVisuals();

private:
    shared_ptr<Deck> deck_;
    int currentCard_;
    unsigned int deckSize_;
    std::vector<QCheckBox*> hideCheckBoxes_;
    QLineEdit *newFields;
    QLabel *cardCounter;
    QVector<QLabel*> fields_;
    QVector<QLabel*> definitions_;
    QPushButton *arrowLeftButton;
    QPushButton *arrowRightButton;
    QPushButton *addCardButton;
    QPushButton *delCardButton;
    QPushButton *showButton;
    QGridLayout *centerContentLayout;

    /**
     * @brief Sets fields and definations to centerContentLayout
     * fields to the left and definations to the right
     */
    void setFieldsAndDefinations();
    /**
     * @brief Updates the defination text to current card
     */
    void updateDefinations();
    /**
     * @brief Create card layout
     */
    void setLayout();

public slots:
    /**
     * @brief adds one to current card and calls updates definations
     */
    void nextCard();
    /**
     * @brief adds one to current card and calls updates definations
     */
    void previousCard();
    /**
     * @brief Makes visible those definations that are marked hidden
     */
    void showHidden();
    /**
     * @brief deletes current card and updates decksize and current card.
     * calls updates definations
     */
    void delCard();
    /**
     * @brief trys to add new card based on the content in newFields lineedit
     * Updates visuals if succesful
     */
    void addCard();

signals:
};

#endif // CARDVISUALS_HH
