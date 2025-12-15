// General
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <unordered_map>

// Utils
#include "../include/utils.hpp"

// ------ Main Code ------ //

using namespace std;
using namespace utils;

const int SEED_SIZE = 1;

unordered_map<string, string> Rules {
  {"F", "||"}, // stem
  {"G", "~"}, // Leaf
  {"H", "\\"}, // branch 1
  {"I", "/"}, // branch 2
  {"J", " ~"} // Leaf 2
};

int main() {

  while (1) {
    srand(time(0));

    vector<string> seed;
    int seedSize = rng(SEED_SIZE);

    for (int i = 0; i < seedSize; i++) {
      int r = rng(2);
      println(r);
      
      seed.push_back(Rules.at("F"));
    }

    vector<string> a = seed;
    vector<string> b;
    vector<vector<string>> history;


    const int MAX_ITER = 15;
    int counter = 1;
    while(counter <= MAX_ITER) {

      clr();
      b.clear();

      b.push_back(" ");
      b.push_back(" ");
      b.push_back(" ");
      b.push_back(" ");
      for (int i = 0; i < a.size(); i++) {
        if (a[i] == Rules.at("F")) {
          b.push_back(Rules.at("F"));
        } else if (a[i-1] == Rules.at("F")) {
          int tmp2 = rng(2);
          int tmp = rng(6);
          switch (tmp) {
            case 1:
              b.push_back(Rules.at("H"));
              break;

            case 2:
              switch (tmp2) {
                case 1:
                  b.push_back(Rules.at("G"));
                  break;

                case 2:
                  b.at(i-2) = Rules.at("G");
                  break;

                default:
                  b.push_back(Rules.at("G"));
                  break;

              }
              break;

            case 3:
              b.at(i-2) = Rules.at("I");
              break;

            case 4:
              b.push_back(" ");
              break;
            case 5:
              b.push_back(" ");
              break;
            case 6:
              b.push_back(" ");
              break;

            default:
              b.push_back(Rules.at("H"));
              break;
          }
        } else if (a[i] == Rules.at("H")) {
          b.push_back(Rules.at("J"));
        } else if (a[i] == Rules.at("I")) {
          b.at(i-1) = Rules.at("G");
        }
      }
      b.push_back(" ");
      history.push_back(b);
      a = b;

      for (const auto& generation : history) {
        for (const auto& symbol : generation) {
          cout << symbol;
        }
        cout << endl;
      } 

      counter++;
      this_thread::sleep_for(chrono::milliseconds(100));
      
    }
    this_thread::sleep_for(chrono::seconds(1));
  }

  return 0;
}
