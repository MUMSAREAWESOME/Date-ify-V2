#pragma once

#include <iostream>
#include <cstdio>
#include <algorithm>
#include <string>

// Custom HEADERS
#include "helper.hpp"
#include "classes.hpp"

inline int input(std::string& choice) {

    /* ------------------------
        Gets a string as input
       ------------------------ */

    getline(std::cin, choice);

    // Error check
    if (std::cin.fail()) {
      return 1;
    }
    
    trim(choice); // Clean white space

    if (choice.empty()) return 2; // No blank inputs

    transform(choice.begin(), choice.end(), choice.begin(), ::tolower); // Lowercase it
    
    return 0;
}

inline int check(Player& player, std::string& choice) {

    /* ------------------------------------
        Check the string given for comands
       ------------------------------------ */
    
    std::string time;

    if (player.time == 0) time = "Morning";
    else if (player.time == 1) time = "Midday";
    else if (player.time == 2) time = "Night";

    if (choice[0] == 'q') return 1;
    else if (player.turns >= 0  && (choice[0] == 'g' && choice[1] == 'i')) player.give("gift");
    else if (choice[0] == 's' && choice[1] == 'l') player.sleep();
    else if (choice[0] == 'a' && choice[1] == 'd') player.advance();
    else if (choice[0] == 'c' && choice[1] == 'h') printf("Health: %d\nDay: %d\nTurns: %d\nTime: %s\nRomance %f\n", player.health, player.day, player.turns, time.c_str(), player.romance); // Using printf for readability
    else if (choice[0] == 'w' && choice[1] == 'o') player.work();
    else if (choice[0] == 'e' && choice[1] == 'a') player.eat();
    else if (choice[0] == 'h' && choice[1] == 'e') player.help();
    else if (choice[0] == 't' && choice[1] == 'a') player.talk();
    else if (choice[0] == 's' && choice[1] == 'h') player.shop();
    else printf("Not a valid comand.\n");
    
    return 0;
}

inline void topPrint(const Player& player) {
    if (player.turns == 0) printf("You should probably use 'advance' to move time foward.\n");
    else if (player.time == 2 && player.turns == 0) printf("You should probably ues 'sleep' to advance the day.\n");
    
    printf("$ ");
}

inline void gameLoop(Player& player) {
    
    /* ------------------------
        MAIN LOOP FOR THE GAME
       ------------------------ */
    
    while (true) {
    
        topPrint(player);

        // Input

        std::string choice;

        int tmp = input(choice);
    
        if (tmp == 1) {
            printf("What the actual fuck bro just do it better and fucking do better with your life.\n");
            printf("The game will now safely exit!\n");
            break;
        }
        else if (tmp == 2) continue;

        // Input checking
        tmp = check(player, choice);

        if (tmp == 1) {
            break;
        }
    }   
}
