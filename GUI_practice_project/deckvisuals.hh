#ifndef DECKVISUALS_HH
#define DECKVISUALS_HH

#include <QWidget>
#include <QPushButton>
#include <QLabel>

class DeckVisuals : public QWidget
{
    Q_OBJECT
public:
    DeckVisuals(QWidget *parent = nullptr,
                QString deckName = "",
                QString cardsInDeck = "0");
    ~DeckVisuals();

private:
    QString deckName_;
    QString numOfCards_;
    QPushButton * openDeckButton;
    QLabel *cardsInDeckLabel_;
    QPushButton *deleteDeckButton_;

private slots:
    /**
     * @brief sends signal that delete button has been clicked
     */
    void delClicked();
    /**
     * @brief sends signal that open button has been clicked
     */
    void openClicked();

signals:
    /**
     * @brief informs mainWindow that delete button has been clicked
     * @param deckName tells which deck button has been clicked
     */
    void delDeck(QString deckName);
    /**
     * @brief informs mainWindow that open button has been clicked
     * @param deckName tells which deck button has been clicked
     */
    void openDeck(QString deckName);

};

#endif // DECKVISUALS_HH
