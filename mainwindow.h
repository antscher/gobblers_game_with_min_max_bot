#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include "board.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleCellClick(int row, int col);  // Gère le clic sur une case
    void PlacePiece();                      // Passe en mode "placer une pièce"
    void MovePiece();                       // Passe en mode "déplacer une pièce"
    void startNewGame();                    // Démarrer une nouvelle partie
    void selectGameMode();                  // Sélectionner le mode de jeu (Humain vs Humain ou Humain vs Bot)

private:
    int botDifficulty; // 1 = Facile (random), 2 = Difficile (MinMax)
    enum ActionMode { None, Placing, MovingSource, MovingDestination };
    ActionMode currentMode = None;  // Mode actuel de l'action

    Board board;                 // Plateau du jeu
    Player currentPlayer;        // Joueur en cours

    QGridLayout *gridLayout;     // Grille du plateau
    QPushButton *buttons[3][3];  // Boutons pour les cellules du plateau
    QLabel *statusLabel;         // Label pour afficher l'état du jeu

    QGridLayout *player1House;   // Maison du joueur 1 (Grille des pièces restantes)
    QGridLayout *player2House;   // Maison du joueur 2 (Grille des pièces restantes)

    int selectedRow = -1;        // Ligne sélectionnée pour le déplacement
    int selectedCol = -1;        // Colonne sélectionnée pour le déplacement

    bool againstBot;             // Indique si le jeu se fait contre un bot

    QPushButton *newGameButton;     // Bouton Nouvelle Partie
    QPushButton *placePieceButton;  // Bouton pour placer une pièce
    QPushButton *movePieceButton;   // Bouton pour déplacer une pièce

    void updateBoardDisplay();      // Met à jour l'affichage du plateau
    void updatePlayerHouses();      // Met à jour l'affichage des maisons des joueurs
    void checkWinner();             // Vérifie s'il y a un gagnant
    void resetGame();               // Réinitialise le plateau pour une nouvelle partie
    Size selectPieceSize();         // Affiche une boîte de dialogue pour choisir la taille de la pièce

    void updateStatusMessage();     // Met à jour le message de statut en fonction de l'état actuel
    void playBotTurn();
    void selectBotDifficulty();

    void resizeEvent(QResizeEvent *event);
    void updateFontSize(QWidget *widget, int baseSize);
    void updateGlobalFontSize();
    void updateHouseFontSize();
};

#endif // MAINWINDOW_H
