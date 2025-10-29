#ifndef JOUEUR_H
#define JOUEUR_H

#include "board.h"
#include <iostream>
#include "evaluation.h"

// Classe pour gérer les interactions joueur-machine
class Joueur {
private:
    Player player;
    Board* game;
    int robot;



    // Fonction pour afficher un message d'erreur en fonction de StatusEnum
    void messageErreur(StatusEnum status);

public:
    // Constructeur
    Joueur(Player current_player, Board* board_game,int robot = 0);

    // Demander un placement de pièce
    bool askPlacement();

    // Demander un mouvement de pièce
    bool askMove();

    // Fonction pour saisir un entier dans un intervalle donné
    int saisirInt(int min, int max);

    Player getPlayer();

    void nextPlayer();

    void setRobot();

    bool bot_random();

    bool tour_robot();

    bool botPlay();

};

#endif // JOUEUR_H

