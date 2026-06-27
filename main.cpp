#include <iostream>
#include <windows.h>
#include<map>
#include <math.h>
#include <fstream>
#include <vector>
#include <set>
#include "Creature.h"
#include "Ability.h"
#include "Title.h"
#include "Load-save.h"

/**
 * std::string capslock (std::string text)
 * @param text -> regular string
 * @return text - > the same characters as in parameter,
 * but capitalised
 */
std::string capslock (std::string text){
    for(int i=0;i<text.length();i++){
        text[i]= toupper(text[i]);
    }
    return text;
}

/**
 * void helprules()
 * prints help menu about basic game rules
 */
void helprules(){
    HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
    std::cout<<"The whole event consist of ";
    SetConsoleTextAttribute(kon, 11);
    std::cout<<"FOUR ROUNDS";
    SetConsoleTextAttribute(kon, 15);
    std::cout<<". In each round you compete against one enemy team, consisting of up to 6 creatures."<<std::endl;
    std::cout<<"There can be only 2 creatures fighting each other at the same time."<<std::endl;
    std::cout<<"During fight you can try do one of the following:"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"\t> ATTACK";
    SetConsoleTextAttribute(kon, 15);std::cout<<" - try to hit enemy with basic DMG"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"\t> EVOLVE";
    SetConsoleTextAttribute(kon, 15);std::cout<<" - with enough EXP you can upgrade two different FSC's stats, up to 2 times"<<std::endl;
    SetConsoleTextAttribute(kon, 14);std::cout<<"\t> POWER";
    SetConsoleTextAttribute(kon, 15);std::cout<<"- use FSC uniqe ability, (as long as it has some left)"<<std::endl;
    SetConsoleTextAttribute(kon, 13);std::cout<<"\t> SWAP";
    SetConsoleTextAttribute(kon, 15);std::cout<<"- you can change currently fighting for next one in team still fighting, but you'll lose your turn"<<std::endl;

    std::cout<<"After loosing all HPs creature gets knocked down and can't fight in ths round anymore,\nbut don't worry - it will be well and rested for the next round."<<std::endl;
    std::cout<<"To get to the next round you have to knock out every FSC from enemy team.\n"<<std::endl;
    std::cout<<"Also, if your in doubt, have some questions, and/or suffer from sclerosis, during fight you can try typing "<<std::endl;
    SetConsoleTextAttribute(kon, 11);std::cout<<"\t> 'HELP'";
    SetConsoleTextAttribute(kon, 15);std::cout;std::cout<<" - allowing you to read these useful information once again"<<std::endl;

    std::string check="";
    SetConsoleTextAttribute(kon, 8);
    std::cout << "type anything to continue\n";
    std::cin>>check;

}

/**
 * void helpeffectiveness()
 * prints help menu about attack effectiveness dependence from creatures' types
 */
void helpeffectiveness() {
    HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(kon, 15);std::cout<<"This table shows in what conquers which fighter has the congenital advantage"<<std::endl;
    SetConsoleTextAttribute(kon, 15);std::cout<<"The ";
    SetConsoleTextAttribute(kon, 11);std::cout<<"X";
    SetConsoleTextAttribute(kon, 15);std::cout<<" show when attack is more effective\nand ";
    SetConsoleTextAttribute(kon, 11);std::cout<<"#";
    SetConsoleTextAttribute(kon, 15);std::cout<<" show the opposite situation\n\n\n";
    SetConsoleTextAttribute(kon, 12);std::cout<<"A";
    SetConsoleTextAttribute(kon, 11);std::cout<<"       ATTACKED"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"T";
    SetConsoleTextAttribute(kon, 15);std::cout<<"  #  X     X        Water"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"T";
    SetConsoleTextAttribute(kon, 15);std::cout<<"        #  X  X  X  Earth"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"A";
    SetConsoleTextAttribute(kon, 15);std::cout<<"     #        X  #  Air"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"C";
    SetConsoleTextAttribute(kon, 15);std::cout<<"  #  #        X  X  Fire"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"K";
    SetConsoleTextAttribute(kon, 15);std::cout<<"  #  X     #  #     Ice"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"E";
    SetConsoleTextAttribute(kon, 15);std::cout<<"  X     X  #     #  Steel"<<std::endl;
    SetConsoleTextAttribute(kon, 12);std::cout<<"R";
    SetConsoleTextAttribute(kon, 11);std::cout<<"  W  E  A  F  I  S  \n\n"<<std::endl;
}

/**
 * void helpstats()
 * displays description of creature statistics and attacks' dependence on types
 */
void helpstats(){
    HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
    int check;
    SetConsoleTextAttribute(kon, 15);std::cout<<"<Type> - attack effectiveness is dependent from both FSC's and its enemy's types\n";
    SetConsoleTextAttribute(kon, 10);std::cout<<"Health Points - how much it can take before passing out till end of the round\n";
    SetConsoleTextAttribute(kon, 9);std::cout<<"Skill, chance of dodging attack\n";
    SetConsoleTextAttribute(kon, 12);std::cout<<"Damage - how many HPs enemy will lose by single basic hit\n";
    SetConsoleTextAttribute(kon, 11);std::cout<<"Experience -  collecting it allows for FSC to evolve, boosting TWO of its statistics\n";
    SetConsoleTextAttribute(kon, 14);std::cout<<"Power Uses - how many times during one round FSC can use its unique power\n\n";

    helpeffectiveness();

}


/**
 * void helpFSCpower(int diff)
 * @param diff -> difficulty, used when creating new creature object
 * displays statistics of specific creature, also describing its unique power
 */
void helpFSCpower(int diff){
    std::set<std::string> names;
    names.insert("RORAND");
    names.insert("KASSEL");
    names.insert("AUSSIE");
    names.insert("TON");
    names.insert("DUSTAIN");
    names.insert("BILLAW");
    names.insert("BEGUZ");
    names.insert("ZEDEP");
    names.insert("BENTER");
    names.insert("WOJO");
    names.insert("POTZZ");
    names.insert("FRACE");
    names.insert("GANUS");
    names.insert("MELLY");
    names.insert("ACILLATEM");

    std::vector<Creature *> list;
    list.push_back(new Rorand(diff));
    list.push_back(new Kassel(diff));
    list.push_back(new Aussie(diff));
    list.push_back(new Ton(diff));
    list.push_back(new Dustain(diff));
    list.push_back(new Billaw(diff));
    list.push_back(new Beguz(diff));
    list.push_back(new Zedep(diff));
    list.push_back(new Benter(diff));
    list.push_back(new Wojo(diff));
    list.push_back(new Potzz(diff));
    list.push_back(new Frace(diff));
    list.push_back(new Ganus(diff));
    list.push_back(new Melly(diff));
    list.push_back(new Acillatem(diff));

    std::map<std::string, int> m;
    m.insert({"RORAND", 0});
    m.insert({"KASSEL", 1});
    m.insert({"AUSSIE", 2});
    m.insert({"TON", 3});
    m.insert({"DUSTAIN", 4});
    m.insert({"BILLAW", 5});
    m.insert({"BEGUZ", 6});
    m.insert({"ZEDEP", 7});
    m.insert({"BENTER", 8});
    m.insert({"WOJO", 9});
    m.insert({"POTZZ", 10});
    m.insert({"FRACE", 11});
    m.insert({"GANUS", 12});
    m.insert({"MELLY", 13});
    m.insert({"ACILLATEM", 14});
    HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
    std::string check="";
    while(check==""){
        SetConsoleTextAttribute(kon, 15);
     std::cout<<"Type FSC's ";
        SetConsoleTextAttribute(kon, 11);
        std::cout<<"name ";
        SetConsoleTextAttribute(kon, 15);
        std::cout<<"to find out what its power is.\n\n";
        std::cin>>check;
        check= capslock(check);
        boolean realname=false;
        for(auto it:names){
            if(it==check)realname=true;
        }
        if(realname){
            auto it=m.find(check);
            list[it->second]->powerdescription();
        }
            if(check!="CONTINUE") {
                SetConsoleTextAttribute(kon, 15);std::cout<< "\nType ";
                SetConsoleTextAttribute(kon, 11);std::cout<<"'CONTINUE'";
                SetConsoleTextAttribute(kon, 15);std::cout<<"to leave this help menu, or...\n";
                check = "";
            }



    }
}
/**
 * void helpFSCs(int diff)
 * @param diff -> difficulty, used when creating new creature object
 * shows list of available creatures, along with their battle statistics
 */
void helpFSCs(int diff){
    HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(kon, 15); std::cout<<"This is the list and statistics of basic FSCs, before any evolutions or upgrades\n\n";
std::vector<Creature> list;
    list.push_back(Rorand(diff));
    list.push_back(Kassel(diff));
    list.push_back(Aussie(diff));
    list.push_back(Ton(diff));
    list.push_back(Dustain(diff));
    list.push_back(Billaw(diff));
    list.push_back(Beguz(diff));
    list.push_back(Zedep(diff));
    list.push_back(Benter(diff));
    list.push_back(Wojo(diff));
    list.push_back(Potzz(diff));
    list.push_back(Frace(diff));
    list.push_back(Ganus(diff));
    list.push_back(Melly(diff));
    list.push_back(Acillatem(diff));
    for(Creature FSC: list){
        FSC.Status();
        std::cout<<"\n";
    }

}

/**
 * void HELP()
 * prints main help menu, directing to every other help menu
 */
void HELP() {
    HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(kon, 15); std::cout<<"Welcome to HELP menu! Type one of the phrases listed below,"<<std::endl;
    std::cout<<"to receive access to information, which hopefully will dispel any of your doubts\n"<<std::endl;
    SetConsoleTextAttribute(kon, 11); std::cout<<"'RULES'";
    SetConsoleTextAttribute(kon, 15); std::cout<<" - see basic rules of 'FSC:cbm'"<<std::endl;
    SetConsoleTextAttribute(kon, 11); std::cout<<"'POWER'";
    SetConsoleTextAttribute(kon, 15); std::cout<<" - what ability belongs to specific FSC"<<std::endl;
    SetConsoleTextAttribute(kon, 11); std::cout<<"'STATS'";
    SetConsoleTextAttribute(kon, 15); std::cout<<" - what all those colorful signs next to FSC's name mean?"<<std::endl;
    SetConsoleTextAttribute(kon, 11); std::cout<<"'LIST'";
    SetConsoleTextAttribute(kon, 15); std::cout<<" - see all available FSCs"<<std::endl;
    SetConsoleTextAttribute(kon, 11); std::cout<<"'BACK'";
    SetConsoleTextAttribute(kon, 15); std::cout<<" - you type it here, when you're ready to go back to playing"<<std::endl;

    std::string check="";
    while (check == "") {
        std::cin >> check;
        if (capslock(check) == "POWER") { helpFSCpower(0); }
        else if (capslock(check) == "STATS") { helpstats();}
        else if (capslock(check) == "LIST") { helpFSCs(0);}
        else if (capslock(check) == "RULES") { helprules();}
        else if (capslock(check) != "BACK") {
            std::cout << "Type one of the phrases on the list^^^\n\n";
            check = "";
        }
    }
}

int main() {
    boolean gameactive=true;
    while(gameactive) {
        Titlescreen();
        boolean fighttime=true;
        std::vector<Creature *> yourteam;
        std::vector<Creature *> enemyteam;
        Saves load_save=Saves(yourteam,0,0);
        HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
        int roundnum = 0;
        int difficulty = 5;
        std::string check = "";
        while (check != "NEWGAME" && check !="CONTINUE") {
            std::string diff;
            SetConsoleTextAttribute(kon, 15);
            std::cout << "Type ";
            SetConsoleTextAttribute(kon, 11);
            std::cout << "'NEWGAME'";
            SetConsoleTextAttribute(kon, 15);
            std::cout << " to start from beginning\nor ";
            SetConsoleTextAttribute(kon, 11);
            std::cout << "'CONTINUE";
            SetConsoleTextAttribute(kon, 15);
            std::cout << " to resume the tournament.";
            SetConsoleTextAttribute(kon, 15);
            std::cout << ".\n";
            SetConsoleTextAttribute(kon, 8);
            std::cin >> check;
            check = capslock(check);
            if (check == "NEWGAME") { }
            else {
                if (check == "CONTINUE") {
                    yourteam=load_save.gameload();
                    difficulty=load_save.getdiff();
                    roundnum=load_save.getroundnum();
                }
                else {
                        SetConsoleTextAttribute(kon, 15);
                        std::cout << "Incorrect value selected.\n" << std::endl;
                    }
                }
            }

switch(roundnum){
            case 0:
                SetConsoleTextAttribute(kon, 15);
        std::cout << "\nIn ";
        SetConsoleTextAttribute(kon, 11);
        std::cout << "'Fighting Space Creatures, ";
        SetConsoleTextAttribute(kon, 10);
        std::cout << "Commanded By Minors' ";
        SetConsoleTextAttribute(kon, 15);
        std::cout << "(not an actual trademark) player's goal" << std::endl;
        std::cout << "is victory in intergalactic, interdimensional, interschool FSCs tournament. " << std::endl;
        std::cout << "First things first:\n" << std::endl;

        while (difficulty != 0 && difficulty != 1 && difficulty != 2) {
            std::string diff;
            SetConsoleTextAttribute(kon, 15);
            std::cout << "Select difficulty by typing ";
            SetConsoleTextAttribute(kon, 10);
            std::cout << "'EASY'   ";
            SetConsoleTextAttribute(kon, 14);
            std::cout << "'NORMAL' ";
            SetConsoleTextAttribute(kon, 15);
            std::cout << "or ";
            SetConsoleTextAttribute(kon, 4);
            std::cout << "'HARD'";
            SetConsoleTextAttribute(kon, 15);
            std::cout << ".\n";
            SetConsoleTextAttribute(kon, 8);
            std::cout << "the size of the opposing team in each round (4,5,5,6) (4,5,6,6) (6,6,6,6)\n";
            std::cin >> diff;
            diff = capslock(diff);
            if (diff == "EASY") { difficulty = 0; }
            else {
                if (diff == "NORMAL") { difficulty = 1; }
                else {
                    if (diff == "HARD") { difficulty = 2; }
                    else {
                        SetConsoleTextAttribute(kon, 15);
                        std::cout << "Incorrect value selected.\n" << std::endl;
                    }
                }
            }
        }


        SetConsoleTextAttribute(kon, 15);
        std::cout << "It's time to form your team. Below you can see battle statistics of FSCs.\n\n\n";
        helpstats();
        SetConsoleTextAttribute(kon, 8);
        std::cout << "type anything to continue\n";
        std::cin>>check;
        helpFSCs(difficulty);

        SetConsoleTextAttribute(kon, 15);
        std::cout << "Is it enough information? If you want to know the unique power of one FSC,\ntype ";
        SetConsoleTextAttribute(kon, 11);
        std::cout<<"'POWER'";
        SetConsoleTextAttribute(kon, 15);
        std::cout<<" and then type his name\n";
        std::cout << "If you think you're ready to continue, type 'CONTINUE'\n\n";
        check="";
        while(check=="") {
            std::cin>>check;
            if(capslock(check)=="POWER"){helpFSCpower(difficulty);}else if(capslock(check)!="CONTINUE"){std::cout<<"Type 'CONTINUE' or 'POWER'\n\n";check="";}
        }

        SetConsoleTextAttribute(kon, 15);
        std::cout<<"Now after seeing all options, ";
        SetConsoleTextAttribute(kon, 11);
        std::cout<<"choose 6 different creatures";
        SetConsoleTextAttribute(kon, 15);
        std::cout<<" you want to be added to your team,\nby typing their ";
        SetConsoleTextAttribute(kon, 11);
        std::cout<<"NAMES.\n\n";


        yourteam.clear();

        for(int i=0; i<6;i++) {
            std::set<std::string> names;
            names.insert("RORAND");
            names.insert("KASSEL");
            names.insert("AUSSIE");
            names.insert("TON");
            names.insert("DUSTAIN");
            names.insert("BILLAW");
            names.insert("BEGUZ");
            names.insert("ZEDEP");
            names.insert("BENTER");
            names.insert("WOJO");
            names.insert("POTZZ");
            names.insert("FRACE");
            names.insert("GANUS");
            names.insert("MELLY");
            names.insert("ACILLATEM");

            std::vector<Creature *> list;
            list.push_back(new Rorand(difficulty));
            list.push_back(new Kassel(difficulty));
            list.push_back(new Aussie(difficulty));
            list.push_back(new Ton(difficulty));
            list.push_back(new Dustain(difficulty));
            list.push_back(new Billaw(difficulty));
            list.push_back(new Beguz(difficulty));
            list.push_back(new Zedep(difficulty));
            list.push_back(new Benter(difficulty));
            list.push_back(new Wojo(difficulty));
            list.push_back(new Potzz(difficulty));
            list.push_back(new Frace(difficulty));
            list.push_back(new Ganus(difficulty));
            list.push_back(new Melly(difficulty));
            list.push_back(new Acillatem(difficulty));

            std::map<std::string, int> m;
            m.insert({"RORAND", 0});
            m.insert({"KASSEL", 1});
            m.insert({"AUSSIE", 2});
            m.insert({"TON", 3});
            m.insert({"DUSTAIN", 4});
            m.insert({"BILLAW", 5});
            m.insert({"BEGUZ", 6});
            m.insert({"ZEDEP", 7});
            m.insert({"BENTER", 8});
            m.insert({"WOJO", 9});
            m.insert({"POTZZ", 10});
            m.insert({"FRACE", 11});
            m.insert({"GANUS", 12});
            m.insert({"MELLY", 13});
            m.insert({"ACILLATEM", 14});
            std::cin>>check;
            check=capslock(check);
            boolean goodname=false;

            for(auto it:names){
                if(it==check){goodname=true;
                }
            }
            for(Creature * it : yourteam){
                if(capslock(it->getname())==check){
                    goodname=false;
                std::cout<<"DIFFERENT names"<<std::endl;}
            }
            if(goodname){

                SetConsoleTextAttribute(kon, 15);
                std::cout<<"Great choice! ";
                SetConsoleTextAttribute(kon, 11);
                std::cout<<5-i;
                SetConsoleTextAttribute(kon, 15);
                std::cout<<" more.";
                auto it = m.find(check);
                yourteam.push_back(list[it->second]);


            }else{
                SetConsoleTextAttribute(kon, 15);
                std::cout<<"You need to choose name of one of existing creatures!";
                i--;
            }
        }
        std::cout<<"Awesome! Your team is assembled. Just one last one look...\n\n";
        for(Creature * it: yourteam){
            it->Status();
        }
        SetConsoleTextAttribute(kon, 8);
        std::cout << "type anything to continue\n";
        std::cin>>check;

        SetConsoleTextAttribute(kon, 11);
        std::cout<<"...And here you go - you and your team are ready to participate in tournament!\n"<<std::endl;
        SetConsoleTextAttribute(kon, 15);
        std::cout<<"Okay, maybe there are some more things you should know..."<<std::endl;

        helprules();


        break;

        case 1:

        SetConsoleTextAttribute(kon, 2);
        std::cout<<"\n\n\n\n\n 888888ba   .88888.  dP     dP 888888ba  888888ba     d88"<<std::endl;
        std::cout<<" 88    `8b d8'   `8b 88     88 88    `8b 88    `8b     88"<<std::endl;
        std::cout<<"a88aaaa8P' 88     88 88     88 88     88 88     88     88"<<std::endl;
        std::cout<<" 88   `8b. 88     88 88     88 88     88 88     88     88"<<std::endl;
        std::cout<<" 88     88 Y8.   .8P Y8.   .8P 88     88 88    .8P     88"<<std::endl;
        std::cout<<" dP     dP  `8888P'  `Y88888P' dP     dP 8888888P     d88P\n\n\n\n\n"<<std::endl;


        SetConsoleTextAttribute(kon, 15);
        std::cout << "\nLook! It's second team!\n\n";
        SetConsoleTextAttribute(kon, 8);
        std::cout << "type anything to continue\n";
        std::cin>>check;


//in first round enemy has only non-fire and non-earth type FSCs
check="";
while(check=="") {
    int enemynumber;
    boolean oknum;
    switch (difficulty) {
        case 0:
            enemynumber = 4;
            break;
        case 1:
            enemynumber = 4;
            break;
        case 2:
            enemynumber = 6;
            break;
    }
    std::set<int> m;
    for (int i = 0; i < enemynumber; i++) {

        int diff = difficulty;

        std::vector<Creature *> list;
        list.push_back(new Aussie(diff));
        list.push_back(new Ton(diff));
        list.push_back(new Dustain(diff));
        list.push_back(new Benter(diff));
        list.push_back(new Wojo(diff));
        list.push_back(new Potzz(diff));
        list.push_back(new Frace(diff));
        list.push_back(new Ganus(diff));
        list.push_back(new Melly(diff));
        list.push_back(new Acillatem(diff));
        int choice = (int) rand() % 10 + 0;
        oknum = true;
        for (auto it: m) {
            if (it == choice)oknum = false;
        }

        if (oknum) {
            enemyteam.push_back(list[choice]);
            m.insert(choice);
        } else { i--; }
    }
    m.clear();
    SetConsoleTextAttribute(kon, 12);
    std::cout << "\nEnemy team:\n\n";
    for (auto it: enemyteam) {
        it->Status();
    }


    SetConsoleTextAttribute(kon, 15);
    std::cout << "\nLook! Those FSCs are about to evolve!\n\n";
    SetConsoleTextAttribute(kon, 8);
    std::cout << "type anything to continue\n";
    std::cin >> check;


    switch (difficulty) {
        case 0:
            enemynumber = (int) rand() % 4 + 0;
            enemyteam[enemynumber]->addEXP(200);
            oknum=true;
            while(oknum) {

                std::string ev1 =
                        rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                               : "SKILL"));
                std::string ev2 =
                        rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                               : "SKILL"));
                if (ev1 != ev2) {
                    oknum = false;
                    enemyteam[enemynumber]->evolve(ev1,ev2);
                }
            }break;
        case 1:
            enemynumber = (int) rand() % 4 + 0;
            enemyteam[enemynumber]->addEXP(200);
            oknum=true;
            while(oknum) {

                std::string ev1 =
                        rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                               : "SKILL"));
                std::string ev2 =
                        rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                               : "SKILL"));
                if (ev1 != ev2) {
                    oknum = false;
                    enemyteam[enemynumber]->evolve(ev1,ev2);
                }
            }
            break;
        case 2:
            for (int i = 0; i < 2; i++) {
                enemynumber = (int) rand() % 6 + 0;
                oknum = true;
                for (auto it: m) {
                    if (it = enemynumber)oknum = false;
                }
                std::string ev1 =
                        rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                               : "SKILL"));
                std::string ev2 =
                        rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                               : "SKILL"));
                if (oknum && ev1 != ev2) {
                    m.insert(enemynumber);
                    enemyteam[enemynumber]->addEXP(200);
                    enemyteam[enemynumber]->evolve(ev1, ev2);
                } else {
                    i--;
                }

            }
            break;
    }

    SetConsoleTextAttribute(kon, 12);
    std::cout << "\nEnemy team:\n\n";
    for (auto it: enemyteam) {
        it->Status();
    }
    SetConsoleTextAttribute(kon, 10);
    std::cout << "\nYour team:\n";
    for (auto it: yourteam) {
        it->Status();
    }

}
        break;

        case 2:
                SetConsoleTextAttribute(kon, 13);
        std::cout<<"\n\n\n\n\n 888888ba   .88888.  dP     dP 888888ba  888888ba     d8888b."<<std::endl;
        std::cout<<" 88    `8b d8'   `8b 88     88 88    `8b 88    `8b        `88 "<<std::endl;
        std::cout<<"a88aaaa8P' 88     88 88     88 88     88 88     88    .aaadP' "<<std::endl;
        std::cout<<" 88   `8b. 88     88 88     88 88     88 88     88    88'     "<<std::endl;
        std::cout<<" 88     88 Y8.   .8P Y8.   .8P 88     88 88    .8P    88.     "<<std::endl;
        std::cout<<" dP     dP  `8888P'  `Y88888P' dP     dP 8888888P     Y88888P \n\n\n\n\n"<<std::endl;

        SetConsoleTextAttribute(kon, 15);
        std::cout << "\nLook! It's second team!\n\n";
        SetConsoleTextAttribute(kon, 8);
        std::cout << "type anything to continue\n";
        std::cin>>check;


//in second round enemy has only non-water and non-ice type FSCs
        check="";
        while(check=="") {
            int enemynumber;
            boolean oknum;
            switch (difficulty) {
                case 0:
                    enemynumber = 5;
                    break;
                case 1:
                    enemynumber = 5;
                    break;
                case 2:
                    enemynumber = 6;
                    break;
            }
            std::set<int> m;
            for (int i = 0; i < enemynumber; i++) {

                int diff = difficulty;

                std::vector<Creature *> list;
                list.push_back(new Rorand(diff));
                list.push_back(new Kassel(diff));
                list.push_back(new Aussie(diff));
                list.push_back(new Ton(diff));
                list.push_back(new Dustain(diff));
                list.push_back(new Billaw(diff));
                list.push_back(new Beguz(diff));
                list.push_back(new Zedep(diff));
                list.push_back(new Melly(diff));
                list.push_back(new Acillatem(diff));
                int choice = (int) rand() % 10 + 0;
                oknum = true;
                for (auto it: m) {
                    if (it == choice)oknum = false;
                }

                if (oknum) {
                    enemyteam.push_back(list[choice]);
                    m.insert(choice);
                } else { i--; }
            }
            m.clear();
            SetConsoleTextAttribute(kon, 12);
            std::cout << "\nEnemy team:\n\n";
            for (auto it: enemyteam) {
                it->Status();
            }

            SetConsoleTextAttribute(kon, 15);
            std::cout << "\nLook! Those FSCs are about to evolve!\n\n";
            SetConsoleTextAttribute(kon, 8);
            std::cout << "type anything to continue\n";
            std::cin >> check;


            switch (difficulty) {
                case 0:
                    enemynumber = (int) rand() % 4 + 0;
                    enemyteam[enemynumber]->addEXP(200);
                    oknum=true;
                    while(oknum) {

                        std::string ev1 =
                                rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                                       : "SKILL"));
                        std::string ev2 =
                                rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                                       : "SKILL"));
                        if (ev1 != ev2) {
                            oknum = false;
                            enemyteam[enemynumber]->evolve(ev1,ev2);
                        }
                    }break;
                case 1:
                    enemynumber = (int) rand() % 4 + 0;
                    enemyteam[enemynumber]->addEXP(200);
                    oknum=true;
                    while(oknum) {

                        std::string ev1 =
                                rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                                       : "SKILL"));
                        std::string ev2 =
                                rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                                       : "SKILL"));
                        if (ev1 != ev2) {
                            oknum = false;
                            enemyteam[enemynumber]->evolve(ev1,ev2);
                        }
                    }
                    break;
                case 2:
                    for (int i = 0; i < 2; i++) {
                        enemynumber = (int) rand() % 6 + 0;
                        oknum = true;
                        for (auto it: m) {
                            if (it = enemynumber)oknum = false;
                        }
                        std::string ev1 =
                                rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                                       : "SKILL"));
                        std::string ev2 =
                                rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                                       : "SKILL"));
                        if (oknum && ev1 != ev2) {
                            m.insert(enemynumber);
                            enemyteam[enemynumber]->addEXP(200);
                            enemyteam[enemynumber]->evolve(ev1, ev2);
                        } else {
                            i--;
                        }

                    }
                    break;
            }

            SetConsoleTextAttribute(kon, 12);
            std::cout << "\nEnemy team:\n\n";
            for (auto it: enemyteam) {
                it->Status();
            }
            SetConsoleTextAttribute(kon, 12);
            std::cout << "\nYour team:\n";
            for (auto it: yourteam) {
                it->Status();
            }


        }




        break;

        case 3:

            SetConsoleTextAttribute(kon, 9);

        std::cout <<"\n\n\n\n\n 888888ba   .88888.  dP     dP 888888ba  888888ba     d8888b. "<<std::endl;
        std::cout <<" 88    `8b d8'   `8b 88     88 88    `8b 88    `8b        `88 "<<std::endl;
        std::cout <<"a88aaaa8P' 88     88 88     88 88     88 88     88     aaad8' "<<std::endl;
        std::cout <<" 88   `8b. 88     88 88     88 88     88 88     88        `88 "<<std::endl;
        std::cout <<" 88     88 Y8.   .8P Y8.   .8P 88     88 88    .8P        .88 "<<std::endl;
        std::cout <<" dP     dP  `8888P'  `Y88888P' dP     dP 8888888P     d88888P \n\n\n\n\n"<<std::endl;
        SetConsoleTextAttribute(kon, 8);
        std::cout << "type anything to continue\n";
        std::cin>>check;
        SetConsoleTextAttribute(kon, 15);



        break;

            case 4:
                SetConsoleTextAttribute(kon, 14);

        std::cout <<"\n\n\n\n\n 888888ba   .88888.  dP     dP 888888ba  888888ba     dP   dP "<<std::endl;
        std::cout <<" 88    `8b d8'   `8b 88     88 88    `8b 88    `8b    88   88 "<<std::endl;
        std::cout <<"a88aaaa8P' 88     88 88     88 88     88 88     88    88aaa88 "<<std::endl;
        std::cout <<" 88   `8b. 88     88 88     88 88     88 88     88         88 "<<std::endl;
        std::cout <<" 88     88 Y8.   .8P Y8.   .8P 88     88 88    .8P         88 "<<std::endl;
        std::cout <<" dP     dP  `8888P'  `Y88888P' dP     dP 8888888P          dP \n\n\n\n\n"<<std::endl;

        SetConsoleTextAttribute(kon, 8);
        std::cout << "type anything to continue\n";
        std::cin>>check;
        SetConsoleTextAttribute(kon, 15);


        break;

}

if(roundnum!=0){

    SetConsoleTextAttribute(kon, 8);
    std::cout<<"Type anything to continue";
    check="";
    std::cin>>check;
    SetConsoleTextAttribute(kon, 11);
    std::cout<<"\n\n\nBoth teams are ready, it is time for action"<<std::endl;
    SetConsoleTextAttribute(kon, 10);
    std::cout<<"\n\n\n\n\n\t\t\tReady?";
    SetConsoleTextAttribute(kon, 14);
    std::cout<<"\n.\n.\n.\n.\n\t\t\tSet";
    SetConsoleTextAttribute(kon, 8);
    std::cout<<"...";
    SetConsoleTextAttribute(kon, 12);
    check="";
    std::cin>>check;
    std::cout<<"\n.\n.\n.\n.\n\t\t\tFIGHT"<<std::endl;
    Creature * yourfighter=yourteam[0];
    Creature * enemyfighter=enemyteam[0];
    while(fighttime){
if(yourfighter->getHP()<0) {
    for (int j = 0; j < 6; j++) {
        if (yourteam[j]->getHP() != 0) {
            yourfighter = yourteam[j];
        }
    }
}
        if(enemyfighter->getHP()<0) {
            for (int j = 0; j < 6; j++) {
                if (enemyteam[j]->getHP() != 0) {
                    enemyfighter = enemyteam[j];
                }
            }
        }
        SetConsoleTextAttribute(kon, 10);std::cout<<"Your ";
        yourfighter->Status();

        SetConsoleTextAttribute(kon, 12);std::cout<<"Enemy ";
        enemyfighter->Status();
        check="";
        while(check==""){
            SetConsoleTextAttribute(kon, 11);std::cout<<"\n'ATTACK'   'POWER'   'EVOLVE'   'SWAP'   'HELP'"<<std::endl;
            SetConsoleTextAttribute(kon, 15);
            std::cin>>check;check= capslock(check);
            if(check=="ATTACK"){
                SetConsoleTextAttribute(kon, 12);
                std::cout<<"-"<<yourfighter->Attack(enemyfighter)<<" to "<<enemyfighter->getname()<<std::endl;check="";
            }else if(check=="EVOLVE"){
                if(yourfighter->getEXP()>=yourfighter->getMAX_EXP()){
                    std::cout<<"Choose two different upgrades from 'DMG' 'HP' 'POWER' 'SKILL'"<<std::endl;
                    std::cin>>check; std::string up1= capslock(check);
                    std::cin>>check; std::string up2= capslock(check);
                    switch(yourfighter->checkEvolutionPossibility(up1,up2)){
                        case 0:
                            check="";
                        yourfighter->evolve(up1,up2);
                    break;
                        case 1:
                            std::cout<<"One of chosen aspects has been already upgraded twice"<<std::endl;
                            break;
                        case 2:
                            std::cout<<"You need to choose two different upgrades"<<std::endl;
                            break;
                    }
                }else{SetConsoleTextAttribute(kon, 12); std::cout<<"Not enough EXP"<<std::endl;}
            }else if(check=="POWER"){yourfighter->Power(enemyfighter);check="";}if(check=="SWAP"){
                std::string fname=yourfighter->getname();
                for(int i=0;i<6;i++){
                    if(yourteam[i]->getname()==yourfighter->getname()){
                     for(int j=i+1;j<i+6;j++){
                         if(yourteam[j%6]->getHP()!=0){
                             yourfighter=yourteam[j%6];
                         }
                     }
                        i=6;
                    }
                }
                if(fname!=yourfighter->getname()){
                    check="";
                }
            }else if(check=="HELP"){
                HELP();
            }
            if(check==""){
                check="p";
            }
        }

        if(yourfighter->getHP()<=0){
            SetConsoleTextAttribute(kon, 12);
            std::cout<<"\n\nYour "<<yourfighter->getname()<<" is out of fight!!!\n"<<std::endl;
            for(int i=0;i<yourteam.size();i++){
                if(yourteam[i]->getHP()!=0){yourfighter=yourteam[i];i=yourteam.size();}
            }
        }
        if(enemyfighter->getHP()<=0){
            SetConsoleTextAttribute(kon, 11);
            std::cout<<"\n\nEnemy's "<<enemyfighter->getname()<<" has been knocked out!!!\n"<<std::endl;
            for(int i=0;i<enemyteam.size();i++){
                if(enemyteam[i]->getHP()!=0){enemyfighter=enemyteam[i];i=enemyteam.size();}
            }
        }

        SetConsoleTextAttribute(kon, 10);std::cout<<"\nYour ";
        yourfighter->Status();

        SetConsoleTextAttribute(kon, 12);std::cout<<"Enemy ";
        enemyfighter->Status();
        std::cout<<"\n";

if(enemyfighter->getEXP()>enemyfighter->getMAX_EXP()){

}
    if(rand() % 100 + 1>50) {
        boolean oknum = true;
        while (oknum) {

            std::string ev1 =
                    rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                           : "SKILL"));
            std::string ev2 =
                    rand() % 100 + 1 < 25 ? "DMG" : (rand() % 100 + 1 < 33 ? "HP" : (rand() % 100 + 1 > 50 ? "POWER"
                                                                                                           : "SKILL"));
            if (ev1 != ev2) {
                oknum = false;
                enemyfighter->evolve(ev1, ev2);
            }
        }
    }else{
        if(rand() % 100 + 1>25){
            std::cout<<"-"<<enemyfighter->Attack(yourfighter)<<" to "<<yourfighter->getname()<<std::endl;
        }
        else{
            enemyfighter->Power(yourfighter);
        }
    }













        if(yourfighter->getHP()<=0){
            SetConsoleTextAttribute(kon, 12);
            std::cout<<"\n\nYour "<<yourfighter->getname()<<" is out of fight!!!\n"<<std::endl;
            for(int i=0;i<yourteam.size();i++){
                if(yourteam[i]->getHP()!=0){yourfighter=yourteam[i];i=yourteam.size();}
            }
        }
        if(enemyfighter->getHP()<=0){
            SetConsoleTextAttribute(kon, 11);
            std::cout<<"\n\nEnemy's "<<enemyfighter->getname()<<" has been knocked out!!!\n"<<std::endl;
            for(int i=0;i<enemyteam.size();i++){
                if(enemyteam[i]->getHP()!=0){enemyfighter=enemyteam[i];i=enemyteam.size();}
            }
        }
        boolean eliminated=true;
        for(auto it:yourteam){if(it->getHP()!=0)eliminated=false;}
        for(auto it:enemyteam){if (it->getHP() != 0)eliminated = false;}
        if(eliminated){
            fighttime=false;
        }
    }

}
roundnum++;
        load_save=Saves(yourteam,difficulty,roundnum);
        std::string exit="";

        while (exit != "YES" && exit != "NO") {
            SetConsoleTextAttribute(kon, 15);
            std::cout <<"\n\nWould you like to take a break, and finish game later?\n Type 'YES' to save progress and leave, or 'NO' to continue playing"<<std::endl;
            std::cin>>exit;
            exit= capslock(exit);
            if (exit == "YES"||exit=="NO"){ if(exit=="YES") {
                load_save.gamesave();
                gameactive=false;
                }
            }
                    else {
                        SetConsoleTextAttribute(kon, 15);
                        std::cout << "Incorrect value selected.\n" << std::endl;
                    }
                }


    }
    return 0;
}
