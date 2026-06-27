//
// Created by macie on 18.06.2022.
//

#ifndef POKEMONY_LOAD_SAVE_H
#define POKEMONY_LOAD_SAVE_H
#include <iostream>
#include <map>
#include <fstream>
#include<vector>
#include "Creature.h"
#include "Ability.h"

class Saves {
private:
    std::vector <Creature *> team;
    int diff;
    int roundnum;
public:
    /**
     * Save(std::vector<Creature *> team, int diff, int roundnum)
     * @param team  - vector containing info about player's team of creatures
     * @param diff  - game's difficulty level
     * @param roundnum  - number of round before game was saved
     *
     * saves game's progress - state of all team, level, and difficulty chosen at start
     */
    Saves(std::vector<Creature *> team, int diff, int roundnum){
        this->team=team;
        this->diff=diff;
        this->roundnum=roundnum;
    }
    /**
     * void gamesave()
     * saves all info about game progress in .txt file
     */
    void gamesave() {
        std::ofstream saving("fscsave.txt");
        saving << diff << std::endl;

        saving << roundnum << std::endl;
        for (int i = 0; i < 6; i++) {
            team[i]->rest();
            saving << team[i]->getspecies() << " " << team[i]->getname() << " " << team[i]->getHP() << " "
                   << team[i]->getSKILL() << " " << team[i]->getDMG() << " "<<team[i]->getEXP()<< " ";
            saving << team[i]->getPOWUSES() << " " << team[i]->getPOWDUR() << " " << team[i]->getPOWFORCE() << " "<<team[i]->getupgrades()<<std::endl;
        }
        saving.close();
    }

    /**
     * std::vector<Creature *>gameload()
     * @return team - vector containing player's fighters
     * loads all info about last played game
     */
    std::vector<Creature *>gameload() {
        std::ifstream file("fscsave.txt");
        file >> diff;
        file>> roundnum;
        for (int i = 0; i < 6; i++) {
            int species;
            file >> species;
            switch(species){
                case 0:team.push_back(  new Rorand(diff));break;
                case 1:team.push_back(  new Kassel(diff));break;
                case 2:team.push_back(  new Aussie(diff));break;
                case 3:team.push_back(  new Ton(diff));break;
                case 4:team.push_back(  new Dustain(diff));break;
                case 5:team.push_back(  new Billaw(diff));break;
                case 6:team.push_back(  new Beguz(diff));break;
                case 7:team.push_back( new Zedep(diff));break;
                case 8:team.push_back( new Benter(diff));break;
                case 9:team.push_back( new Wojo(diff));break;
                case 10:team.push_back( new Potzz(diff));break;
                case 11:team.push_back( new Frace(diff));break;
                case 12:team.push_back( new Ganus(diff));break;
                case 13:team.push_back( new Melly(diff));break;
                case 14:team.push_back( new Acillatem(diff));break;

            }

            double x;
            std::string O;
            file >> O;team[i]->setname(O);
            file >> x;team[i]->setHP(x);
            file >> x;team[i]->setSKILL(x);
            file >> x;team[i]->setDMG(x);
            file >> x;team[i]->setEXP(x);
            file >> x;team[i]->setPOWUSES(x);
            file >> x;team[i]->setPOWDUR(x);
            file >> x;team[i]->setPOWFORCE(x);
            file >> x;team[i]->setupgrades(0,x);
            file >> x;team[i]->setupgrades(1,x);
            file >> x;team[i]->setupgrades(2,x);
            file >> x;team[i]->setupgrades(3,x);
        }


        //for(int i=0;i<6;i++){team[i]->Status();}

        file.close();
        return team;

    }

    /**
     * int getdiff()
     * @return int setting difficulty level
     * it allows to get saved difficulty level into the game
     */
    int getdiff(){return diff;}

    /**
     * int getroundnum()
     * @return int describing before which round the game was stopped
     * it allows to get saved round number into the game
     */
    int getroundnum(){return roundnum;}
};
#endif //POKEMONY_LOAD_SAVE_H
