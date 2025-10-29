
#include "MainWindow.h"
#include "joueur.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QDialog>
#include <QPushButton>
#include <QButtonGroup>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), currentPlayer(PLAYER_1), currentMode(None), selectedRow(-1), selectedCol(-1), againstBot(false) {
    QWidget *centralWidget = new QWidget(this);

    // Layout principal (Horizontal : Plateau à gauche, Infos à droite)
    QHBoxLayout *mainLayout = new QHBoxLayout;

    // Layout gauche : Plateau de jeu
    QVBoxLayout *leftLayout = new QVBoxLayout;

    // Grille du plateau
    gridLayout = new QGridLayout;
    gridLayout->setSpacing(2); // Espacement entre les boutons
    QWidget *gridContainer = new QWidget(this);
    gridContainer->setLayout(gridLayout);
    this->setStyleSheet("background-color: #434343;"); // Arrière-plan gris

    // Dynamique : Adapter les dimensions du plateau à la taille disponible
    int buttonSize = std::min(centralWidget->width(), centralWidget->height()) / DIMENSIONS;

    for (int i = 0; i < DIMENSIONS; ++i) {
        for (int j = 0; j < DIMENSIONS; ++j) {
            buttons[i][j] = new QPushButton(this);
            buttons[i][j]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding); // Permet de s'étendre
            buttons[i][j]->setMinimumSize(buttonSize, buttonSize); // Taille minimale
            updateFontSize(buttons[i][j], 5); // Mise à jour initiale de la police
            gridLayout->addWidget(buttons[i][j], i, j);

            // Connecter chaque bouton à handleCellClick
            connect(buttons[i][j], &QPushButton::clicked, [=]() {
                handleCellClick(i, j);
            });
        }
    }


    leftLayout->addWidget(gridContainer);


    // Label pour le statut du jeu
    statusLabel = new QLabel("Joueur 1 : À vous de jouer !      ");
    leftLayout->addWidget(statusLabel);

    // Ajouter le layout gauche au layout principal
    mainLayout->addLayout(leftLayout);

    // Layout droit : Infos sur les joueurs et actions
    QVBoxLayout *rightLayout = new QVBoxLayout;

    // Infos joueur 1 (Maison)
    player1House = new QGridLayout();
    QLabel *player1Label = new QLabel("Maison Joueur 1 :");
    player1Label->setStyleSheet("color: yellow; font-weight: bold;");
    rightLayout->addWidget(player1Label);
    QWidget *player1HouseWidget = new QWidget();
    player1HouseWidget->setLayout(player1House);
    rightLayout->addWidget(player1HouseWidget);

    // Infos joueur 2 (Maison)
    player2House = new QGridLayout();
    QLabel *player2Label = new QLabel("Maison Joueur 2 :");
    player2Label->setStyleSheet("color: blue; font-weight: bold;");
    rightLayout->addWidget(player2Label);
    QWidget *player2HouseWidget = new QWidget();
    player2HouseWidget->setLayout(player2House);
    rightLayout->addWidget(player2HouseWidget);

    // Bouton "Placer une pièce"
    placePieceButton = new QPushButton("Placer une pièce");
    rightLayout->addWidget(placePieceButton);
    placePieceButton->hide(); // Cacher au démarrage
    connect(placePieceButton, &QPushButton::clicked, this, &MainWindow::PlacePiece);

    // Bouton "Déplacer une pièce"
    movePieceButton = new QPushButton("Déplacer une pièce ");
    rightLayout->addWidget(movePieceButton);
    movePieceButton->hide(); // Cacher au démarrage
    connect(movePieceButton, &QPushButton::clicked, this, &MainWindow::MovePiece);

    // Bouton "Nouvelle Partie"
    newGameButton = new QPushButton("Nouvelle Partie");
    rightLayout->addWidget(newGameButton);
    connect(newGameButton, &QPushButton::clicked, this, &MainWindow::startNewGame);

    // Ajouter le layout droit au layout principal
    mainLayout->addLayout(rightLayout);

    // Appliquer le layout principal au widget central
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

    // Initialiser les maisons des joueurs
    updatePlayerHouses();
}


void MainWindow::updateFontSize(QWidget *widget, int baseSize) {
    QFont font = widget->font();
    int buttonSize = std::min(widget->width(), widget->height());
    font.setPointSize(std::max(10, buttonSize / baseSize)); // Taille minimale 10
    widget->setFont(font);
}


void MainWindow::resizeEvent(QResizeEvent *event) {
    QMainWindow::resizeEvent(event); // Appel au comportement par défaut

    // Ajuster les polices globales en fonction de la taille de la fenêtre
    updateGlobalFontSize();

    // Ajuster spécifiquement les tailles de police pour les boutons du tableau
    for (int i = 0; i < DIMENSIONS; ++i) {
        for (int j = 0; j < DIMENSIONS; ++j) {
            updateFontSize(buttons[i][j], 6); // Ajuster encore les boutons du plateau si nécessaire
        }
    }

    // Ajuster la taille de police des maisons des joueurs
    updateHouseFontSize();
}

void MainWindow::updateGlobalFontSize() {
    // Taille de police basée sur la taille de la fenêtre
    int baseFontSize = std::max(10, std::min(width(), height()) / 35);

    // Appliquer la taille de police à tous les boutons
    QList<QPushButton *> allButtons = this->findChildren<QPushButton *>();
    for (QPushButton *button : allButtons) {
        QFont font = button->font();
        font.setPointSize(baseFontSize);
        button->setFont(font);
    }

    // Appliquer la taille de police à tous les QLabel
    QList<QLabel *> allLabels = this->findChildren<QLabel *>();
    for (QLabel *label : allLabels) {
        QFont font = label->font();
        font.setPointSize(baseFontSize);
        label->setFont(font);
    }
}


MainWindow::~MainWindow() {

}

void MainWindow::startNewGame() {
    qDebug() << "Nouvelle Partie démarrée.";

    newGameButton->setEnabled(false); // Désactiver le bouton de nouvelle partie

    // Afficher les boutons "Placer une pièce" et "Déplacer une pièce"
    placePieceButton->show();
    movePieceButton->show();

    // Sélectionner le mode de jeu (affiche une boîte de dialogue)
    selectGameMode();

    // Réinitialiser le plateau de jeu
    resetGame();

    // Mettre à jour le message initial
    updateStatusMessage();
}



void MainWindow::PlacePiece() {
    currentMode = Placing;  // Activer le mode "placer une pièce"
    statusLabel->setText("Cliquez sur une case pour placer une pièce.");
}

void MainWindow::MovePiece() {
    currentMode = MovingSource;  // Activer le mode "déplacer une pièce"
    statusLabel->setText("Cliquez sur une case pour sélectionner une pièce.");
}

Size MainWindow::selectPieceSize() {
    QDialog dialog(this);
    dialog.setWindowTitle("Sélectionnez une taille de pièce");

    QVBoxLayout *layout = new QVBoxLayout;
    QButtonGroup *buttonGroup = new QButtonGroup(&dialog);
    QPushButton *selectedButton = nullptr; // Suivi du bouton cliqué

    for (int size = SMALL; size <= LARGE; ++size) {
        int piecesRemaining = board.getNbPiecesInHouse(currentPlayer, static_cast<Size>(size));
        int baseFontSize = std::max(10, std::min(width(), height()) / 40);
        if (piecesRemaining > 0) {
            QString symbol = (currentPlayer == PLAYER_1) ?
                                 ((size == SMALL) ? "x" : (size == MEDIUM) ? "X" : "#") :
                                 ((size == SMALL) ? "o" : (size == MEDIUM) ? "O" : "@");

            QPushButton *button = new QPushButton(symbol, &dialog);
            QFont font = button->font();
            font.setPointSize(baseFontSize);
            button->setFont(font);
            button->setStyleSheet(currentPlayer == PLAYER_1 ? "color: yellow;" : "color: blue;");
            layout->addWidget(button);
            buttonGroup->addButton(button, size);

            connect(button, &QPushButton::clicked, [&dialog, &selectedButton, button]() {
                selectedButton = button;
                dialog.accept();
            });
        }
    }

    dialog.setLayout(layout);

    if (dialog.exec() == QDialog::Accepted && selectedButton != nullptr) {
        int selectedId = buttonGroup->id(selectedButton);
        if (selectedId != -1) {
            return static_cast<Size>(selectedId);
        }
    }

    return NONE;
}



void MainWindow::handleCellClick(int row, int col) {
    if (currentMode == Placing) {
        // Logique de placement (inchangée)
        Size pieceSize = selectPieceSize();
        if (pieceSize == NONE) {
            QMessageBox::warning(this, "Erreur", "Aucune taille sélectionnée.");
            return;
        }

        StatusEnum result = board.placePiece(currentPlayer, pieceSize, row, col);
        if (result == OK) {
            updateBoardDisplay();
            updatePlayerHouses();
            checkWinner();
            if (board.getWinner() != NO_PLAYER) return;

            currentPlayer = board.nextPlayer(currentPlayer);
        } else {
            QMessageBox::warning(this, "Erreur", "Placement invalide.");
        }

        currentMode = None;
    } else if (currentMode == MovingSource) {
        // Sélection de la source
        if (board.getPlaceHolder(row, col) == currentPlayer) {
            selectedRow = row;
            selectedCol = col;
            currentMode = MovingDestination;
            statusLabel->setText("Cliquez sur une case pour déplacer la pièce.");
        } else {
            QMessageBox::warning(this, "Erreur", "Vous devez sélectionner une pièce qui vous appartient.");
        }
    } else if (currentMode == MovingDestination) {
        // Sélection de la destination
        StatusEnum result = board.movePiece(currentPlayer, selectedRow, selectedCol, row, col);
        if (result == OK) {
            updateBoardDisplay();
            updatePlayerHouses();
            checkWinner();
            if (board.getWinner() != NO_PLAYER) return;

            currentPlayer = board.nextPlayer(currentPlayer);
        } else {
            QMessageBox::warning(this, "Erreur", "Déplacement invalide.");
        }

        selectedRow = -1;
        selectedCol = -1;
        currentMode = None; // Réinitialiser le mode après le déplacement
    }

    // Si le bot joue
    if (againstBot && currentPlayer == PLAYER_2) {
        playBotTurn();
    }

    updateStatusMessage();
}


void MainWindow::updateHouseFontSize() {
    // Taille de police basée sur la taille de la fenêtre
    int baseFontSize = std::max(10, std::min(width(), height()) / 40);

    // Mettre à jour la taille de police des maisons du joueur 1
    for (int i = 0; i < player1House->count(); ++i) {
        QLayoutItem *item = player1House->itemAt(i);
        if (item && item->widget()) {
            QLabel *label = qobject_cast<QLabel *>(item->widget());
            if (label) {
                QFont font = label->font();
                font.setPointSize(baseFontSize);
                label->setFont(font);
            }
        }
    }

    // Mettre à jour la taille de police des maisons du joueur 2
    for (int i = 0; i < player2House->count(); ++i) {
        QLayoutItem *item = player2House->itemAt(i);
        if (item && item->widget()) {
            QLabel *label = qobject_cast<QLabel *>(item->widget());
            if (label) {
                QFont font = label->font();
                font.setPointSize(baseFontSize);
                label->setFont(font);
            }
        }
    }
}



void MainWindow::resetGame() {
    board = Board(); // Réinitialiser le plateau de jeu

    currentPlayer = PLAYER_1; // Le joueur 1 commence
    currentMode = None;       // Réinitialiser le mode d'action
    selectedRow = -1;         // Réinitialiser la ligne sélectionnée
    selectedCol = -1;         // Réinitialiser la colonne sélectionnée

    // Mettre à jour l'affichage du plateau et des maisons
    updateBoardDisplay();
    updatePlayerHouses();

    // Mettre à jour le message initial
    statusLabel->setText("Nouvelle partie : Joueur 1 commence !");
}


void MainWindow::checkWinner() {
    Player winner = board.getWinner();
    if (winner != NO_PLAYER) {
        QString message;
        if (winner == PLAYER_1) {
            message = "Joueur 1 a gagné !";
        } else {
            message = (againstBot ? "L'ordinateur a gagné !" : "Joueur 2 a gagné !");
        }

        QMessageBox::StandardButton reply = QMessageBox::question(
            this, "Victoire", message + "\nVoulez-vous rejouer ?", QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::Yes) {
            // Re-demander le mode de jeu avant de réinitialiser
            selectGameMode();
            resetGame();
        } else {
            // Cacher les boutons avant de fermer
            placePieceButton->hide();
            movePieceButton->hide();
            close();
        }

        return; // Stoppe la partie ici, aucune autre action ne sera effectuée
    }
}


void MainWindow::updateBoardDisplay() {
    for (int i = 0; i < DIMENSIONS; ++i) {
        for (int j = 0; j < DIMENSIONS; ++j) {
            Player owner = board.getPlaceHolder(i, j);
            Size size = board.getPieceSize(i, j);

            QString text = "";
            QString color = "";

            if (owner == PLAYER_1) {
                color = "color: yellow;";
                if (size == SMALL) text = "x";
                else if (size == MEDIUM) text = "X";
                else if (size == LARGE) text = "#";
            } else if (owner == PLAYER_2) {
                color = "color: blue;";
                if (size == SMALL) text = "o";
                else if (size == MEDIUM) text = "O";
                else if (size == LARGE) text = "@";
            }

            buttons[i][j]->setText(text);
            buttons[i][j]->setStyleSheet(color);
        }
    }
}


void MainWindow::updatePlayerHouses() {

    // Vider les layouts avant de les remplir
    QLayoutItem *item;
    while ((item = player1House->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    while ((item = player2House->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    // Ajouter les pièces du joueur 1
    int col = 0, row = 0;
    for (int size = SMALL; size <= LARGE; ++size) {
        int count = board.getNbPiecesInHouse(PLAYER_1, static_cast<Size>(size));
        QString symbol = (size == SMALL) ? "x" : (size == MEDIUM) ? "X" : "#";
        for (int i = 0; i < count; ++i) {
            QLabel *piece = new QLabel(symbol);
            piece->setStyleSheet("color: yellow; font-weight: bold;");
            player1House->addWidget(piece, row, col);
            col = (col + 1) % 2;
            if (col == 0) row++;
        }
    }

    // Ajouter les pièces du joueur 2
    col = 0, row = 0;
    for (int size = SMALL; size <= LARGE; ++size) {
        int count = board.getNbPiecesInHouse(PLAYER_2, static_cast<Size>(size));
        QString symbol = (size == SMALL) ? "o" : (size == MEDIUM) ? "O" : "@";
        for (int i = 0; i < count; ++i) {
            QLabel *piece = new QLabel(symbol);
            piece->setStyleSheet("color: blue; font-weight: bold;");
            player2House->addWidget(piece, row, col);
            col = (col + 1) % 2;
            if (col == 0) row++;
        }
    }
    updateHouseFontSize();
}
void MainWindow::selectGameMode() {
    QDialog dialog(this);
    dialog.setWindowTitle("Sélectionner le mode de jeu");

    QVBoxLayout *layout = new QVBoxLayout;

    QPushButton *humanVsHuman = new QPushButton("Humain vs Humain");
    QPushButton *humanVsBot = new QPushButton("Humain vs Ordinateur");

    int baseFontSize = std::max(10, std::min(width(), height()) / 40);

    QFont font = humanVsHuman->font();
    font.setPointSize(baseFontSize);
    humanVsHuman->setFont(font);
    humanVsBot->setFont(font);



    layout->addWidget(humanVsHuman);
    layout->addWidget(humanVsBot);

    dialog.setLayout(layout);

    connect(humanVsHuman, &QPushButton::clicked, [&]() {
        againstBot = false; // Mode Humain vs Humain
        dialog.accept();
    });

    connect(humanVsBot, &QPushButton::clicked, [&]() {
        againstBot = true; // Mode Humain vs Ordinateur
        dialog.accept();
    });

    dialog.exec();

    if (againstBot) {
        selectBotDifficulty(); // Afficher la fenêtre pour choisir la difficulté
    }
}





void MainWindow::updateStatusMessage() {
    if (currentMode == Placing) {
        statusLabel->setText("Cliquez sur une case pour placer une pièce.");
    } else if (currentMode == MovingSource) {
        statusLabel->setText("Cliquez sur une pièce à déplacer.");
    } else if (currentMode == MovingDestination) {
        statusLabel->setText("Cliquez sur une case pour déplacer la pièce.");
    } else {
        QString playerMessage = (currentPlayer == PLAYER_1) ? "Joueur 1 : À vous de jouer !" :
                                    (againstBot ? "L'ordinateur joue..." : "Joueur 2 : À vous de jouer !");
        statusLabel->setText(playerMessage);
    }
}

void MainWindow::playBotTurn() {
    if (board.getWinner() != NO_PLAYER) return; // Stoppe si un gagnant a été détecté

    Joueur botPlayer(PLAYER_2, &board, botDifficulty);
    bool success = botPlayer.botPlay();

    if (!success) {
        QMessageBox::warning(this, "Erreur", "Le bot n'a pas pu effectuer de coup valide.");
    }

    updateBoardDisplay();
    updatePlayerHouses();
    checkWinner(); // Vérifie après que le bot a joué
    if (board.getWinner() != NO_PLAYER) return; // Stoppe si un gagnant est détecté

    currentPlayer = board.nextPlayer(currentPlayer);
}


void MainWindow::selectBotDifficulty() {
    QDialog dialog(this);
    dialog.setWindowTitle("Choisir la difficulté du bot");

    QVBoxLayout *layout = new QVBoxLayout;

    QPushButton *easyBot = new QPushButton("Facile (Aléatoire)");
    QPushButton *mediumBot = new QPushButton("Moyen (MinMax 2)");
    QPushButton *hardBot = new QPushButton("Difficile (MinMax 3)");

    int baseFontSize = std::max(10, std::min(width(), height()) / 40);
    QFont font = easyBot->font();
    font.setPointSize(baseFontSize);
    easyBot->setFont(font);
    mediumBot->setFont(font);
    hardBot->setFont(font);

    layout->addWidget(easyBot);
    layout->addWidget(mediumBot);
    layout->addWidget(hardBot);

    dialog.setLayout(layout);

    connect(easyBot, &QPushButton::clicked, [&]() {
        botDifficulty = 1; // Bot facile
        dialog.accept();
    });

    connect(mediumBot, &QPushButton::clicked, [&]() {
        botDifficulty = 2; // Bot moyen
        dialog.accept();
    });

    connect(hardBot, &QPushButton::clicked, [&]() {
        botDifficulty = 3; // Bot difficile
        dialog.accept();
    });

    dialog.exec();
}

