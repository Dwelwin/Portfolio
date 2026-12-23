#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <QMenuBar>
#include <QCoreApplication>
#include <QStatusBar>
#include <QScrollArea>
#include <QStackedWidget>
#include <QLineEdit>
#include <QCheckBox>
#include <memory.h>
#include <QLineEdit>

#include "deckmanager.hh"
#include "deckvisuals.hh"
#include "cardvisuals.hh"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


private:
    QMenu* mainMenu_;
    QAction* exitProgramAction_;
    QAction* addDeckAction_;
    QWidget *central;
    QWidget *mainContent;
    QHBoxLayout *mainLayout;
    QStackedWidget *cardStack;
    QWidget *cardView;
    QVBoxLayout *leftLayout;
    QWidget *deckView;
    QLineEdit *addDeckLineEdit;
    QVBoxLayout *deckViewContents;
    QLabel *displayedDeckName;
    QPushButton *studyButton;
    QWidget *sidebarWidget;
    QVBoxLayout *sidebarLayout;
    QScrollArea *sidebarScrollArea;
    std::vector<DeckVisuals*> decks_;
    std::vector<QCheckBox*> checkBoxes_;
    std::shared_ptr<DeckManager> deckManager_;
    QString activeDeck;

    /**
     * @brief Create QtActions for dropdown menu
     */
    void createActions();
    /**
     * @brief Create menu icons for dropdown menu
     */
    void createMenus();
    /**
     * @brief Create whole main window layout and connect widgets
     */
    void createLayout();
    /**
     * @brief Updates decklist to match the longest deckname
     */
    void updateDeckList();

private slots:
    /**
     * @brief Exits program, can be called with ctr+q
     */
    void exitProgram();
    /**
     * @brief Opens file view and adds deck from
     * correctly formated txt file,can be called with ctr+q
     */
    void addDeckFromFile();
    /**
     * @brief delete deck with given name and update visuals if it was the current deck
     * @param deckName deck to be deleted
     */
    void deleteDeck(QString deckName);
    /**
     * @brief open deck with given name and update deckview visuals
     * @param deckName deck to be opened
     */
    void openDeck(QString deckName);
    /**
     * @brief creates new cardVisuals object and displays it
     */
    void displayCards();
    /**
     * @brief creates new deck from user input
     */
    void addDeckFromInput();

signals:

};

#endif // MAINWINDOW_HH
