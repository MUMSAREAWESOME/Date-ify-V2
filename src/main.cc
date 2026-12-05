#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>
#include <vector>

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
  // The player class.
  // This holds all the important deets, i.e. all the variables that drive the game.
  public:
    int health {100}; // If this goes to 0 you die.
    int day {0}; // Rememeber days start at 0 and end at 6. Don't be stupid!
    double romance {0};
    std::string name;
    int money {0};
    std::vector<std::shared_ptr<Gift>> inventory;
    int time {0}; // 0 is morning, 1 is evening and 2 is night.
    int turns {4}; // 4 turns per time of day.
    
    Player(const std::string& NaMe) {
      name = NaMe;
    }

    void work() {    
      if (turns >= 3 && time == 0) {
        std::cout << "Working!\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
        turns -= 3;
        money += 50;
        health -= 25;
        std::cout << "Earned $50 but lost 25 HP!\n";
      }
      else ;
    }

    void timeSwapNormal() {
        time ++;
        turns = 4;
    }

    void sleep() {
      if (time == 2) {
        day ++;
        turns = 4;
      }
    }

    void give(const std::string& target) {
      int targetIndex {-1};
      for (int i = 0; i < inventory.size(); i ++) {
        // Search for the item
        if (inventory[i]->name == target) targetIndex = i;
      }
      if (targetIndex == -1) return;
      romance += inventory[targetIndex]->romanceIncrease; // Add the romance.
      inventory.erase(inventory.begin() + targetIndex); // Remove the specific index.
      std::cout << "Gave Yuki " << target << "!\n";
    }

    bool itemInInv(const std::string& target) {
      for (const std::shared_ptr<Gift>& i : inventory) {
        if (i->name == target) return true;
      }
      return false;
    }

    void shop() {
      // TODO: Build a propper shop.
      std::shared_ptr<Gift> gift {std::make_shared<Gift>("gift", 50)};
      if (!itemInInv("gift") && money >= 50) {
        money -= 50;
        inventory.emplace_back(gift);
        std::cout << "Bought gift!\n";
      }
      else std::cout << "You a broke ass mother fucker!\n";
    }
};

int main() {

  Player player("ShitHead");

  // TODO: Build the game loop.
  
  return 0;
}
