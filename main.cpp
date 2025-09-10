/*
    Description: This program is a simulation of Nintendo's game Mario Kart.
        In this simulation there will be no items, just old fashion racing.
        First the players pick their racers. The player count goes up as the
        players pick the characters, each racers starts at 50.0 distance
        from the finish line.
        There will be intervals of time passing in the race. In each interval
        all the racers can have their priority decreased ONCE. Not every racer
        will have their priority increased every interval. Each passing of time
        is denoted by DONE.
        Once a racer gets to 0.0 or less priority, they finish the race.
        Their place in the race along with their name is displayed at the time.
        Race is over when all racers finish.

    Input: 1) the racers are chosen, still the key word "END" is reached
           2) Each interval is process which consists of Racer name and their
           new priority till keyword "DONE" is reached or every
           3) Keeps giving input like this till all the racers are done.

    Output: Shows each interval, which racers had their priority updated, if
    a racer has been seen in a interval it displays message showcasing that, 
    if a racer is entered into the input stream but is finished it will display
    a message indicating that. Once each racer finishes they are displayed with
    their ranking.
*/

#include "priorityQ.h"
#include "priorityQ.cpp"
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <cctype>

class MarioKart {
public:
    void chooseRacers();
    void startRace();
    void showFinalResults();

private:
    priorityQ<std::string, double> racers;
    std::unordered_map<std::string, bool> seenInInterval;
    std::unordered_set<std::string> finishedRacers;
    std::vector<std::string> finalStandings;
    std::vector<std::string> racerProperNames;  // racer name same as orignal input
    std::unordered_map<std::string, std::size_t> indexProperName;  // make finding element in vector O(1)
    std::size_t amountPlayers{};  // amount of players in match still racing

    std::string makeLowercase(const std::string& prompt);
    void processInterval();
    void resetInterval(std::vector<std::string>& seen);
    void markFinished(std::string& racer, size_t& place);
};  // end mario kart class


int main() {
    MarioKart RainbowRoad;

    RainbowRoad.chooseRacers();
    RainbowRoad.startRace();
    // RainbowRoad.showFinalResults();

    return 0;
}


// ============== Function definitions ======================

/**
 * @brief Reads racer names from the input stream and initializer race data
 * structures till "END" is encountered.
 */
void MarioKart::chooseRacers() {
    std::string racerName;

    while (std::cin >> racerName && racerName != "END") {
        racers.push_back(makeLowercase(racerName), 50.0);
        seenInInterval[makeLowercase(racerName)] = false;
        racerProperNames.push_back(racerName);
        indexProperName[makeLowercase(racerName)] = racerProperNames.size() - 1;
        ++amountPlayers;
    }
}

/**
 * @brief Starts the race loop. Continuously processes race intervals until
 * all racers have finished. Handles input reading, priority updating,
 * and calling finish logic as needed.
 */
void MarioKart::startRace() {
    size_t place = 1;  // the placement the racers finish

    for (size_t interval = 1; amountPlayers != 0; ++interval) {
        std::cout << "\nInterval " << interval << std::endl << std::endl;

        while (amountPlayers != 0 && racers.get_front_priority() <= 0) {
            std::string racer1stPlace = racers.get_front_key();
            markFinished(racer1stPlace, place);
        }

        if (amountPlayers != 0)
            processInterval();
    }
}

/**
 * @brief Displays the final race standings.
 *
 */
void MarioKart::showFinalResults() {
    std::size_t standing = 1;   // rank of player

    for (const auto& racer : finalStandings) {
        std::cout << standing << ". " << racer << std::endl;
        ++standing;
    }
}

/**
 * @brief Takes string which is converted into lower case one character at a
 * time.
 *
 * @param prompt      Reference to the prompt string whose words will be turned
 *                    to lowercase.
 * @return The string that has been converted into lower case.
 */
std::string MarioKart::makeLowercase(const std::string& prompt) {
    std::string lowercaseStr = prompt;  // holds the converted string

    for (auto& ch : lowercaseStr) {
      ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }

    return lowercaseStr;
}

/**
 * @brief Processes one race interval of racer updates from input.
 *  Reads racer names and their priority values from stdin until all active
 *  racers for the interval have been processed or "DONE" is entered.
 *  Updates racer priorities and tracks which racers have been seen.
 */
void MarioKart::processInterval() {
    std::vector<std::string> racersSeen;  // racers seen this interval
    std::string word;

    while (racersSeen.size() != amountPlayers && std::cin >> word && word != "DONE")
    {
        // non-normalized name from input stream
        std::string uneditedName = word;
        std::string lowercaseName = makeLowercase(word);

        // check to see if racer has won
        auto setIT = finishedRacers.find(lowercaseName);
        if (setIT != finishedRacers.end() && *setIT == lowercaseName) {
            std::cout << "Racer has already finished the race!\n" << std::endl;
            continue;  // go to next iteration of loop
        }

        // if racer already seen this interval
        auto mapIT = seenInInterval.find(lowercaseName);
        if (mapIT != seenInInterval.end() && mapIT->second == true) {
            std::cout << "Already updated " << uneditedName
                      << " in this interval!\n" << std::endl;
            continue;  // go to next iteration of loop
        }

        double priority;  // racer priority from input stream

        std::cin >> priority;

        // Store that racer has been seen in local vector and map
        racersSeen.push_back(lowercaseName);
        seenInInterval[lowercaseName] = true;

        std::cout << "Updating " << uneditedName << std::endl;
        racers.decrease_priority(lowercaseName, priority);

        // std::cout << "\nracersSeen size: " << racersSeen.size() << std::endl;   // debug
    }

    resetInterval(racersSeen);
}

/**
 * @brief Resets interval tracking for the next race segment. Marks all racers
 *  in `seen` as unseen in the tracking map so they can be processed again in
 *  the next interval.
 *
 * @param seen Vector of lowercase racer names that were processed in the current interval.
 */
void MarioKart::resetInterval(std::vector<std::string>& seen) {
    for (const auto& element : seen) {
        seenInInterval[element] = false;
    }
}

/**
 * @brief Marks a racer as having finished the race. Adds the racer to the
 * finished set, updates final standings, displays the result, and removes
 * the racer from active competition.
 *
 * @param racer Racer name
 * @param place Current finishing position
 */
void MarioKart::markFinished(std::string& racer, size_t& place) {
    std::size_t index{};   // the index of the name in vector

    // add racer to finished racer set
    finishedRacers.insert(racer);

    auto it = indexProperName.find(racer);
    if (it != indexProperName.end()) {
        index = it->second;
    }

    std::cout << place << " " << racerProperNames[index] << "\n" << std::endl;

    finalStandings.push_back(racerProperNames[index]);
    racers.pop_front();
    ++place;
    --amountPlayers;
}

// EOF
