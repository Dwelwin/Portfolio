#include "mainwindow.hh"
#include "utils.hh"


#include <QDebug>
#include <QFileDialog>
#include <QGroupBox>
#include <QLabel>
#include <QTimer>
#include <QIcon>

//TODO ADD LEADING ZERO TO CARDS IN DECK
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow{parent}
{
    //Create instance of Deckmanager class

    deckManager_ = make_shared<DeckManager>();

    //Create areas for main area and decklist on the side
    createLayout();

    //Create actions and buttons for dropdown menu
    createActions();
    createMenus();

    QString message = tr("Welcome to flashcards. Begin your studying by reading a file containing flashcards,"
                         "or adding a new one manually");
    statusBar()->showMessage(message);

    setWindowTitle(tr("Flashcards2: Electric Boogaloo"));
    setMinimumSize(640, 480);
    resize(640, 480);


}

MainWindow::~MainWindow()
{
}

void MainWindow::createActions()
{
    //Create action for closing the program
    exitProgramAction_ = new QAction(tr("Exit"),this);
    exitProgramAction_->setShortcut(QKeySequence(tr("Ctrl+q")));
    exitProgramAction_->setStatusTip(tr("Exit program. Be adviced all changes are lost on exit"));
    connect(exitProgramAction_, &QAction::triggered, this , &MainWindow::exitProgram);

    //Create action for adding new deck from file
    addDeckAction_ = new QAction(tr("Add deck from file"),this);
    addDeckAction_->setShortcut(QKeySequence(tr("Ctrl+d")));
    addDeckAction_->setStatusTip(tr("Add new deck from file"));
    connect(addDeckAction_, &QAction::triggered, this , &MainWindow::addDeckFromFile);

}

void MainWindow::createMenus()
{

    mainMenu_ = menuBar()->addMenu(tr("Main menu"));
    menuBar()->setStyleSheet("color: black;"
                             "background-color: lightGray;"
                             "selection-background-color: darkGray;");

    mainMenu_->addAction(addDeckAction_);
    mainMenu_->addAction(exitProgramAction_);

}

void MainWindow::createLayout()
{

    //THIS IS PARTLY AI GENERATED CODE #Microsoft Copilot (what ever version Tuni has)

    central = new QWidget(this);
    setCentralWidget(central);

    mainLayout = new QHBoxLayout();
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    central->setLayout(mainLayout);

    mainContent = new QWidget(central);
    mainContent->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    mainLayout->addWidget(mainContent);

    // Create two vertical containers so that left one contains deck and card
    // visuals and the right one contains the decklist

    // Left container
    QWidget *leftContainer = new QWidget(central);
    leftLayout = new QVBoxLayout(leftContainer);
    leftLayout->setContentsMargins(4, 4, 4, 4);
    leftLayout->setSpacing(4);

    //upper half which contains the cards
    cardStack = new QStackedWidget;
    leftLayout->addWidget(cardStack);
    cardView = new QWidget;
    cardStack->addWidget(cardView);

    //And a lower half that contains information about selected deck
    deckView = new QWidget(leftContainer);
    deckView->setStyleSheet("background-color: #ccc;");
    deckView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    deckViewContents = new QVBoxLayout(deckView);

    displayedDeckName = new QLabel("No Deck Selected");
    QLabel *deckViewInfo = new QLabel("Select fields that you want to be hidden when you first see the card");

    //Button for showing the cards
    studyButton = new QPushButton("Study");
    connect(studyButton, &QPushButton::clicked,
            this, &MainWindow::displayCards);

    deckViewContents->addWidget(displayedDeckName);
    deckViewContents->addWidget(deckViewInfo);

    //Labels and line edit for adding new decks manually
    QLabel *instructions = new QLabel("To add deck: Type name and fields separated by spaces and then hit enter");
    addDeckLineEdit = new QLineEdit();

    connect(addDeckLineEdit, &QLineEdit::editingFinished,
            this, &MainWindow::addDeckFromInput);

    //Add all widgets to leftLayout
    leftLayout->addWidget(cardStack, 1);
    leftLayout->addWidget(deckView, 1);
    leftLayout->addWidget(studyButton);
    leftLayout->addWidget(instructions);
    leftLayout->addWidget(addDeckLineEdit);

    // On the right side there is the decklist, that always expands to the Longest deck name
    mainLayout->addWidget(leftContainer, 1);

    sidebarWidget = new QWidget;
    sidebarLayout = new QVBoxLayout(sidebarWidget);
    sidebarLayout->setContentsMargins(4, 4, 4, 4);
    sidebarLayout->setSpacing(4);

    sidebarScrollArea = new QScrollArea;
    sidebarScrollArea->setWidget(sidebarWidget);
    sidebarScrollArea->setWidgetResizable(true);
    sidebarScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    sidebarScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    sidebarScrollArea->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
    sidebarWidget->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);

    mainLayout->addWidget(sidebarScrollArea);

    QLabel *header = new QLabel("Deck Name | Cards in deck | Delete deck");
    sidebarLayout->addWidget(header);
    sidebarLayout->addStretch();

}

void MainWindow::updateDeckList()
{
    //AI CODE (MOSTLY)
    //Clear out old deck entries
    for (DeckVisuals *deck : std::as_const(decks_)) {
        sidebarLayout->removeWidget(deck);
        deck->deleteLater();
    }
    decks_.clear();

    //Add current ones from deckmanager
    std::vector<std::string> deckNames = deckManager_->get_deck_names();
    for (const std::string &deckName : deckNames) {

        unsigned int cardsInDeck = deckManager_->get_deck(deckName)->get_deck_size();

        DeckVisuals *currentDeck = new DeckVisuals(nullptr,QString::fromStdString(deckName),
                                                   QString::number(cardsInDeck));
        //connect the newly made deck to del deck and activete deck

        connect(currentDeck, &DeckVisuals::delDeck,
                this, &MainWindow::deleteDeck);

        connect(currentDeck, &DeckVisuals::openDeck,
                this, &MainWindow::openDeck);

        currentDeck->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sidebarLayout->insertWidget(sidebarLayout->count() - 1, currentDeck);
        decks_.push_back(currentDeck);

        //Why does this work?? Why??? As far as I understand, the problem is
        //Qts way of handleling sizeHints only when neccesery and this here timer
        //triggers event loop which quarentees that the new widget is polished
        //and sidebarWidget->sizeHint() returns the correct value
        QTimer::singleShot(0, this, [this]() {
            sidebarWidget->layout()->activate();
            sidebarWidget->adjustSize();

            int needed = sidebarWidget->sizeHint().width();

            sidebarScrollArea->setMinimumWidth(needed);
        });
    }

}


//Slots start here

void MainWindow::exitProgram()
{
    QCoreApplication::quit();
}

void MainWindow::addDeckFromFile()
{

    //get path to any file the user clicks. You can try to add this instead of /home -> C://User/
    //On windows it opens the working directory
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open text file"), "/home", tr("*.txt"));

    //Since for now we don't need anything but the filename at the end, let's extract it using get_file_name
    //function from utils.hh. Given that it works in string and ui works in QString, we have to do
    //convert it first to std::string
    string fileName = get_file_name(filePath.toStdString());

    if (!deckManager_->read_file(fileName)){
        statusBar()->showMessage("Error: Unable to open file");
    } else {

        updateDeckList();

    }


}

void MainWindow::deleteDeck(QString deckName)
{
    //If we delete the deck current being viewed we want to hide card visuals,
    //deck name and checkboxes
    if (activeDeck == deckName){
        displayedDeckName->setText("No deck selected");
        cardStack->setCurrentWidget(cardView);

        for(QCheckBox* checkbox : checkBoxes_){
            deckViewContents->removeWidget(checkbox);
            checkbox->deleteLater();
        }
        checkBoxes_.clear();
    }

    deckManager_->remove_deck(deckName.toStdString());
    updateDeckList();
}

void MainWindow::openDeck(QString deckName)
{

    //set card stack default.
    cardStack->setCurrentWidget(cardView);

    //Clear previous checkboxes
    for(QCheckBox* checkbox : checkBoxes_){
        deckViewContents->removeWidget(checkbox);
        checkbox->deleteLater();
    }
    //clear checkbox list for new buttons
    checkBoxes_.clear();

    //Get fields and make a list of checkboxes. They are created from get fields, so order is always maintained
    //When study button is clicked we go to display cards that get that list
    Fields deckFields = *deckManager_->get_deck(deckName.toStdString())->get_fields();
    for (std::string field : deckFields){
        QCheckBox *fieldCheckBox = new QCheckBox(QString::fromStdString(field));
        checkBoxes_.push_back(fieldCheckBox);
        deckViewContents->addWidget(fieldCheckBox);

    }

    activeDeck = deckName;
    displayedDeckName->setText(deckName);

}

void MainWindow::displayCards()
{
    //Make sure there is an active deck to feed into cardvisuals
    if (activeDeck == ""){
        return;
    }
    CardVisuals *cardvisual = new CardVisuals(nullptr, deckManager_->get_deck(activeDeck.toStdString()), checkBoxes_);
    cardStack->addWidget(cardvisual);
    cardStack->setCurrentWidget(cardvisual);
}

void MainWindow::addDeckFromInput()
{
    std::string deckParameters = addDeckLineEdit->text().toStdString();

    std::vector<std::string> separatedParameters = split(deckParameters, ' ');
    //Deck needs atleast a name and two fields. Otherwise it wouldn't be much of a
    //flashcard
    if (separatedParameters.size() < 3){
        return;
    }
    //Take the deck name
    std::string deckName = separatedParameters[0];

    //Leave only the field names
    separatedParameters.erase(separatedParameters.begin());

    deckManager_->add_deck(deckName,separatedParameters);
    updateDeckList();

    addDeckLineEdit->clear();

}

