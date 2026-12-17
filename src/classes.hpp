#pragma once

#include <iostream>
#include <memory>
#include <thread>
#include <vector>
#include <chrono>
#include <string>
#include <algorithm>
#include <cstdio>

// Custom HEADER
#include "helper.hpp"


/*
    The player class handles turns
*/


class Gift {
  public:
    std::string name;
    int romanceIncrease;
    Gift(const std::string& nme, const int& inc) {
      name = nme;
      romanceIncrease = inc;
    }
};

class Player {
  /*
    --------------------------------------------------------------------------------
     The player class.
     This holds all the important deets, i.e. all the variables that drive the game.
    --------------------------------------------------------------------------------
  */
  private:  

    bool itemInInv(const std::string& target) {

      /* ----------------------------------
          Checks for smth in the inventory
         ---------------------------------- */
      
      for (const std::shared_ptr<Gift>& i : inventory) {
        if (i->name == target) return true;
      }
      return false;
    }

    bool enoughTurns(const int& amount) {

      /* --------------------------------------------
          Checks if you have enough turns to do smth
         -------------------------------------------- */
      
      if (turns >= amount) return true;
      else printf("You dont have enough turns to complete this action!\n");
      return false;
    }
    
  public:
    int health {100}; // If this goes to 0 you die.
    int day {0}; // Rememeber days start at 0 and end at 6. Don't be stupid!
    double romance {0};
    std::string name;
    int money {0};
    std::vector<std::shared_ptr<Gift>> inventory;
    int time {0}; // 0 is morning, 1 is evening and 2 is night.
    int turns {4}; // 4 turns per time of day.
    
    // TODO: Make this vector 2D with all the sayings for diff romance brackets
    std::vector<std::string> sayings {"Hrmph! What do you want?! Baka~\n", "Why are you bothering me! Baka~!\n", "Anata wa hentai~!\n"};
    
    Player(const std::string& NaMe) {
      name = NaMe;
    }

    void talk() {
      if (!enoughTurns(1)) return;
      int saying {randomNumberRange(0, 2)};
      printf("%s", sayings[saying].c_str());
      turns --;
      romance += 10;
    }

    void work() {    
      if (!enoughTurns(3)) return;
      if (health > 25 && time == 0) {
        printf("Working!\n");
        std::this_thread::sleep_for(std::chrono::seconds(1));
        turns -= 3;
        money += 50;
        health -= 25;
        printf("Earned $50 but lost 25 HP!\n");
      }
      else if (time != 0) printf("Can't work! It's not morning!\n");
      else if (health < 25) printf("Can't work! health 25 or less!\n");
    }

    void advance() {
      if (time == 2) {
        // Stops them having an infinite day
        printf("You cant 'advance' here! It's night time you must be looking to 'sleep' instead.\n");
        return;
      }
      
      if (turns != 0) {
        printf("Your turn count is not zero! Do you still want to advance? [y/n]: ");
        std::string choice;
        getline(std::cin, choice);
        if (choice.empty()) return;
        trim(choice);
        transform(choice.begin(), choice.end(), choice.begin(), ::tolower);
        if (choice[0] != 'y') return;
      }

      time ++;
      turns = 4;

      printf("Time advanced!\n");
    }

    void sleep() {      
      if (turns != 0) {
        printf("Your turn count is not zero! Do you still want to sleep? [y/n]: ");
        std::string choice;
        getline(std::cin, choice);
        if (choice.empty()) return;
        trim(choice);
        transform(choice.begin(), choice.end(), choice.begin(), ::tolower);
        if (choice[0] != 'y') return;
      }
      
      if (time == 2) {
        day ++;
        turns = 4;
        time = 0;
        printf("You slept!\n");
      }
      else printf("You can't sleep! It's still the day!\n");
    }

    void give(const std::string& target) {
      if (time != 1) {
        printf("You can't give now! You can only give at nighttime! No turns consumed.\n");
        return;
      }
      if (!enoughTurns(1)) return;
      int targetIndex {-1};
      for (int i = 0; i < inventory.size(); i ++) {
        // Search for the item
        if (inventory[i]->name == target) targetIndex = i;
      }
      if (targetIndex == -1) {
        printf("You dont have %s! No turns consumed.\n", target.c_str());
        return;
      }
      romance += inventory[targetIndex]->romanceIncrease; // Add the romance.
      inventory.erase(inventory.begin() + targetIndex); // Remove the specific index.
      printf("Gave Yuki %s!\n", target.c_str());
      turns -= 1;
    }

    void shop() {
      // TODO: Build a propper shop.
      std::shared_ptr<Gift> gift {std::make_shared<Gift>("gift", 50)};
      if (!enoughTurns(1)) return;
      if (!itemInInv("gift") && money >= 50) {
        money -= 50;
        inventory.emplace_back(gift);
        std::cout << "Bought gift!\n";
        turns -= 1;
      }
      else printf("You a broke ass motherfucker! No turns were consumed\n");
    }

    void eat() {
      if (!enoughTurns(1)) return;
      
      if (health < 100) {
        health += 20;
        romance += 5;
      }
      else {
        printf("Health already at max!\n");
        romance += 5;
      }

      if (health > 100) health = 100;

      printf("You healed 20 HP and gained 5 romance!\n");
      
      turns -= 1;
    }

    void help() {
      if (time == 0) printf("Current actions available: Work, Eat, Talk, Check, Advance\n");
      else if (time == 1) printf("Current actions available: Shop, Eat, Talk, Check, Advance\n");
      else if (time == 2) printf("Current actions available: Give, Sleep, Eat, Talk, Check");
    }
};
