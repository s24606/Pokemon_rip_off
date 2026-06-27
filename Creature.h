//
// Created by macie on 17.06.2022.
//

#ifndef POKEMONY_CREATURE_H
#define POKEMONY_CREATURE_H

#include "Ability.h"
#include <math.h>

/**
 * double CheckEffectivenessTable(int attacking, int attacked)
 * @param attacking creature
 * @param attacked creature
 * @return what was the value of damage, depending on the types of both creatures
 */
double CheckEffectivenessTable(int attacking, int attacked){
    const double effectivenesstable [6][6] = {
            {0.75,1.3, 1, 1.3,1,1}, //water
            {1,1,0.75,1.3,1.3,1.3}, //earth
            {1,0.75,1,1,1.3,0.75}, //air
            {0.75,0.75,1,1,1.3,1.3}, //fire
            {0.75,1.3, 1,0.75,0.75,1}, //ice
            {1.3,1,1.3,0.75,1,0.75} //steel
    };
    return effectivenesstable [attacking][attacked];
}

/**
 * class Creature
 * class containing all information about specific FSC
 */
class Creature{
protected:
    HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
    int species;
    std::string name;
    int upgrades [4];

    int MAX_HP, HP, DMG,MAX_EXP, EXP, type/*f,a,e,w,i,s*/;
    int diff, roundnum;
    double SKILL;
    Ability AB=Ability("",0,"",0,0);
public:
    Creature(){}
    /**
     * int checkEvolutionPossibility(std::string up1,std::string up2)
     * @param up1 chosen creature's aspect to upgrade
     * @param up2chosen creature's aspect to upgrade
     * @return answers the question "Should this evolution be performed?" and "Why not?"
     * makes sure if evolving should be allowed for specific FSC
     */
    int checkEvolutionPossibility(std::string up1,std::string up2){
        int upgraded1,upgraded2;
        if((up1=="HP"||up1=="DMG"||up1=="SKILL"||up1=="POWER")&&(up2=="HP"||up2=="DMG"||up2=="SKILL"||up2=="POWER")&& up1!=up2 &&EXP>=MAX_EXP){
            if(up1=="HP"){upgraded1=0;}else{
                if(up1=="DMG"){upgraded1=1;}else{
                    if(up1=="SKILL"){upgraded1=2;}else{
                        if(up1=="POWER"){upgraded1=3;}}}}
            if(up2=="HP"){upgraded2=0;}else{
                if(up2=="DMG"){upgraded2=1;}else{
                    if(up2=="SKILL"){upgraded2=2;}else{
                        if(up2=="POWER"){upgraded2=3;}}}}
            if(upgrades[upgraded1]<2&&upgrades[upgraded2]<2){

                upgradestats(upgraded1);
                upgradestats(upgraded2);
                std::cout<<upgrades[0]<<upgrades[1]<<upgrades[2]<<upgrades[3]<<std::endl;
                return 0;

            }else{
                return 1;
            }
        }else{
            return 2;
        }
    }


/**void Status()
 * prints all creature's statistics
 */
void Status(){
    SetConsoleTextAttribute(kon, 15);
    std::cout<<name<<" ";
    switch(type){
        case 0: SetConsoleTextAttribute(kon, 12);std::cout<<"<FIRE> "; break;
        case 1: SetConsoleTextAttribute(kon, 15);std::cout<<"<AIR> "; break;
        case 2: SetConsoleTextAttribute(kon, 6);std::cout<<"<EARTH> "; break;
        case 3: SetConsoleTextAttribute(kon, 1);std::cout<<"<WATER> "; break;
        case 4: SetConsoleTextAttribute(kon, 11);std::cout<<"<ICE> "; break;
        case 5: SetConsoleTextAttribute(kon, 8);std::cout<<"<STEEL> "; break;
    }
    SetConsoleTextAttribute(kon, 15);
    std::cout<<" -{";
    SetConsoleTextAttribute(kon, 11);
    std::cout<<EXP;
    int upgradessum=0;
    for(int i=0;i<4;i++){upgradessum+=upgrades[i];}
    if(upgradessum!=6)std::cout<<"/"<<MAX_EXP<<" ";else std::cout<<" ";
    SetConsoleTextAttribute(kon, 14);
    std::cout<<AB.getUSES()<<"/"<<AB.getMAX_USES()<<" ";
    SetConsoleTextAttribute(kon, 10);
    std::cout<<HP<<"/"<<MAX_HP<<" ";
    SetConsoleTextAttribute(kon, 9);
    std::cout<<SKILL<<" ";
    SetConsoleTextAttribute(kon, 4);
    std::cout<<DMG;
    SetConsoleTextAttribute(kon, 15);
    std::cout<<"}- "<<std::endl;


}
/**
 * int Attack(Creature * enemy)
 * @param enemy  - victim
 * @return       - it's used to show-off performed harm and its scale
 * performs assault on another creature
 */
int Attack(Creature * enemy){
        int DMGeffective;
        if(rand() % 100 + 1>=enemy->getSKILL()*100) {
            DMGeffective=DMG*CheckEffectivenessTable(this->type,enemy->gettype()) ;
            switch(diff) {
                case 0:this->addEXP(DMGeffective<= enemy->getHP() ? 175 * DMGeffective / enemy->getMAX_HP() : 175 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                case 1:  switch(roundnum) {
                        case 0: this->addEXP(DMGeffective <= enemy->getHP() ? 100 * DMGeffective / enemy->getMAX_HP() : 100 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                        case 1: this->addEXP(DMGeffective <= enemy->getHP() ? 150 * DMGeffective / enemy->getMAX_HP() : 150 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                        case 2: this->addEXP(DMGeffective <= enemy->getHP() ? 200 * DMGeffective / enemy->getMAX_HP() : 200 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                        case 3: this->addEXP(DMGeffective <= enemy->getHP() ? 250 * DMGeffective / enemy->getMAX_HP() : 250 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                    }
                    break;
                case 2: switch(roundnum) {
                        case 0: this->addEXP(DMGeffective <= enemy->getHP() ? 100 * DMGeffective / enemy->getMAX_HP() : 100 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                        case 1: this->addEXP(DMGeffective <= enemy->getHP() ? 125 * DMGeffective / enemy->getMAX_HP() : 125 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                        case 2: this->addEXP(DMGeffective <= enemy->getHP() ? 150 * DMGeffective / enemy->getMAX_HP() : 150 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                        case 3: this->addEXP(DMGeffective <= enemy->getHP() ? 200 * DMGeffective / enemy->getMAX_HP() : 200 * (DMGeffective - enemy->getHP())/enemy->getMAX_HP());break;
                    }
                    break;
            }
            enemy->takeDMG(DMGeffective);

        }else DMGeffective=0;
        return DMGeffective;

    }

    int getspecies(){return species;}
    std::string getname(){return name;};
    int getMAX_HP(){return MAX_HP;}
    int getHP(){return HP;}
    double getSKILL(){return SKILL;}
    int getDMG(){return DMG;}
    int getEXP(){return EXP;}
    int getMAX_EXP(){return MAX_EXP;}

    /**
     * std::string getupgrades()
     * @return gives string, saying how many upgrades was made to each aspect of the creture
     * mainly used to tell if evolution should be allowed
     */
    std::string getupgrades(){return std::to_string(upgrades[0])+" "+std::to_string(upgrades[1])+" "+std::to_string(upgrades[2])+" "+std::to_string(upgrades[3])+" ";}
    int gettype(){return type;}

    /**
     * void takeDMG
     * @param takenDMG
     * takes away some HPs when creature is successfully attacked
     */
    void takeDMG(int takenDMG){HP-=takenDMG;}


    int getPOWUSES(){return AB.getUSES();}
    int getPOWDUR(){return AB.getDUR();}
    double getPOWFORCE(){return AB.getPFORCE();}
    int getdifficulty(){return diff;}

    void setname(std::string name){this->name=name;}
    void setHP(int HP){this->HP=this->MAX_HP=HP;}
    void setSKILL(double SKILL){this->SKILL=SKILL;}
    void setDMG(int DMG){this->DMG=DMG;}
    void setEXP(int EXP){this->EXP=EXP;}
    void setPOWUSES(int USES){AB.setUSES(USES);}
    void setPOWDUR(int DUR){AB.setDUR(DUR);}
    void setPOWFORCE(double PFORCE){AB.setPFORCE(PFORCE);}
    void setupgrades(int i,int x){this->upgrades[i]=x;}
    void setroundnum(int roundnum){this->roundnum=roundnum;}







    void addEXP(int gain){EXP+=gain;}//cheating

    /**
     * void upgradestats(int upgraded)
     * @param upgraded describes WHAT aspects will be changed
     * gives better statistics to a creature
     */
    void upgradestats(int upgraded){
        upgrades[upgraded]++;
        switch(upgraded){
            case 0: HP=(int)(HP*1.2);MAX_HP=(int)(MAX_HP*1.2);break;
            case 1: DMG=(int)(DMG*1.25);break;
            case 2: SKILL=round(SKILL*1.2*100)/100;break;
            case 3: powerupgrade();break;
        }
    }
    /**
     * void evolve(std::string up1, std::string up2)
     * @param up1 what aspect will be changed
     * @param up2 -=-
     * combines upgrading statistics and levelling up
     */
    void evolve(std::string up1, std::string up2){
        int checker = checkEvolutionPossibility(up1,up2);
        if(checker==1){
            SetConsoleTextAttribute(kon, 4);
            std::cout<<"At least one of selected creature's aspects is already upgraded twice.\n";
            SetConsoleTextAttribute(kon, 15);
        }else{if(checker==2){
                SetConsoleTextAttribute(kon, 4);
                std::cout<<up1<<up2<<"Select two different aspects, from the list above.\n";
                SetConsoleTextAttribute(kon, 15);
        }else{
                EXP-=MAX_EXP;
                int upgradessum=0;
                for(int i=0;i<4;i++){upgradessum+=upgrades[i];}
                if(upgradessum==2){this->name.push_back('e');this->name.push_back('u');this->name.push_back('s');}else{
                    if(upgradessum==4){
                        std::string temp="Pro-";
                        for(int i=0;i<this->name.length();i++){temp.push_back(this->name[i]);}
                        this->name=temp;
                    }else{ if(upgradessum==6){std::string temp="Grand ";
                    for(int i=0;i<this->name.length();i++){temp.push_back(this->name[i]);}
                    this->name=temp;}
                    }
                }
                if(MAX_EXP==150){MAX_EXP=200;}else{if(MAX_EXP==200&&diff!=0){MAX_EXP=250;}else if(MAX_EXP==250){MAX_EXP=5000;}}
                SetConsoleTextAttribute(kon, 11);
                std::cout<<"evolution done successfully!\n";
                this->Status();
                SetConsoleTextAttribute(kon, 15);
        }}
    }


    /**
     * void powerupgrade()
     * upgrade specifically for abilities
     */
    void powerupgrade(){
        if(AB.getCAT()=="WEAKENING")AB.increaseUSES();
        else if(AB.getCAT()=="STRENGTHEN") AB.increaseDUR();
        else if(AB.getCAT()=="ATTACK") AB.increasePFORCE();
        else std::cout<<"ERRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR";
    }

    /**
     * virtual void powerdescription()
     * describes to a player what power creature has, and what it can do using it
     * overridden by all subclasses
     */
    virtual void powerdescription(){}
    /**
     * virtual void Power(Creature * enemy)
     * does something, differently depending which subclass it is
     * @param enemy - sometimes it sometimes it does something to other FSC, sometimes to itself
     */
    virtual void Power(Creature * enemy){}

    /**
     * void rest()
     * 'refills' creature's HP after finished round
     */
    void rest(){
        HP=MAX_HP;
        AB.rest();
    }
};







/**
 * 15 subclasses
 */
class Rorand : public Creature {
public:
    Rorand(int diff) {
        this->species=0;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Rorand";
        this->HP = this->MAX_HP=136;
        this->SKILL=0.24;
        this->DMG =44;
        this->type=0;
        this->AB = Ability("Firewall",3,"ATTACK",0.4,1);
    }
    Rorand (const Rorand &old){

    };
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Gives back part ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of the damage taken\n";
    }
};

class Kassel : public Creature {
public:
    Kassel(int diff) {
        this->species=1;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Kassel";
        this->HP = this->MAX_HP=105;
        this->SKILL=0.25;
        this->DMG =37;
        this->type=0;
        this->AB = Ability("Flamethrower",2,"ATTACK",0.4,0);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Performs ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"3";
        SetConsoleTextAttribute(kon, 15);std::cout<<" attacks, each having ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 12);std::cout<<"DMG";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of the basic attack\n";
    }
};

class Aussie : public Creature {
public:
    Aussie(int diff) {
        this->species=2;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Aussie";
        this->HP = this->MAX_HP=98;
        this->SKILL=0.14;
        this->DMG =39;
        this->type=1;
        this->AB = Ability("Whirlwind",2,"ATTACK",1.3,0);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"One powerful hit, having ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 12);std::cout<<"DMG";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of the basic attack\n";
    }
};


class Ton : public Creature {
public:
    Ton(int diff) {
        this->species=3;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Ton";
        this->HP = this->MAX_HP=152;
        this->SKILL=0.08;
        this->DMG =43;
        this->type=1;
        this->AB = Ability("Vacuuming",1,"WEAKENING",0,0);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Deprives enemy of ";
        SetConsoleTextAttribute(kon, 14);std::cout<<1;
        SetConsoleTextAttribute(kon, 15);std::cout<<" use of his power\n";
    }
};


class Dustain : public Creature {
public:
    Dustain(int diff) {
        this->species=4;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Dustain";
        this->HP = this->MAX_HP=117;
        this->SKILL=0.18;
        this->DMG =43;
        this->type=1;
        this->AB = Ability("Haze",2,"STRENGTHEN",0.75,0);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Increses chance of dodging attacks to ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" for ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"2";
        SetConsoleTextAttribute(kon, 15);std::cout<<" rounds\n";

    }
};


class Billaw : public Creature {
public:
    Billaw(int diff) {
        this->species=5;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Billaw";
        this->HP = this->MAX_HP=112;
        this->SKILL=0.19;
        this->DMG =40;
        this->type=2;
        this->AB = Ability("Quicksand",3,"WEAKENING",0,2);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Enemy has ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" chance to dodge attack for ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getDUR();
        SetConsoleTextAttribute(kon, 15);std::cout<<" rounds\n";

    }
};

class Beguz : public Creature {
public:
    Beguz(int diff) {
        this->species=6;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Beguz";
        this->HP = this->MAX_HP=82;
        this->SKILL=0.25;
        this->DMG =38;
        this->type=2;
        this->AB = Ability("Quake",2,"WEAKENING",1.75,1);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Attack dealing ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of basic ";
        SetConsoleTextAttribute(kon, 12);std::cout<<" DMG";
        SetConsoleTextAttribute(kon, 15);std::cout<<", which also stuns enemy for ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getDUR();
        SetConsoleTextAttribute(kon, 15);std::cout<<" round(s)\n";

    }
};

class Zedep : public Creature {
public:
    Zedep(int diff) {
        this->species=7;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Zedep";
        this->HP = this->MAX_HP=130;
        this->SKILL=0.15;
        this->DMG =47;
        this->type=2;
        this->AB = Ability("Highground",2,"WEAKENING",1,3);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Gives FSC ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" chance to hit the target, for ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getDUR();
        SetConsoleTextAttribute(kon, 15);std::cout<<" rounds\n";

    }
};

class Benter : public Creature {
public:
    Benter(int diff) {
        this->species=8;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Benter";
        this->HP = this->MAX_HP=130;
        this->SKILL=0.15;
        this->DMG =47;
        this->type=3;
        this->AB = Ability("Tsunami",3,"ATTACK",1.8,0);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Attack dealing ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of basic ";
        SetConsoleTextAttribute(kon, 12);std::cout<<" DMG";
        SetConsoleTextAttribute(kon, 15);std::cout<<", with ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"(100%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" chance of hitting the target\n";

    }
};

class Wojo : public Creature {
public:
    Wojo(int diff) {
        this->species=9;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Wojo";
        this->HP = this->MAX_HP=105;
        this->SKILL=0.25;
        this->DMG =40;
        this->type=3;
        this->AB = Ability("Fountain",3,"ATTACK",0.45,3);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Performs ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getDUR();
        SetConsoleTextAttribute(kon, 15);std::cout<<" attacks, each having ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 12);std::cout<<"DMG";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of the basic attack\n";
    }
};

class Potzz : public Creature {
public:
    Potzz(int diff) {
        this->species=10;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Potzz";
        this->HP = this->MAX_HP=105;
        this->SKILL=0.25;
        this->DMG =40;
        this->type=3;
        this->AB = Ability("Puddle",3,"WEAKENING",0.75,3);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Enemy's chances of hitting your FSC are ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<(1-AB.getPFORCE())*100<<"%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" for ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getDUR();
        SetConsoleTextAttribute(kon, 15);std::cout<<" rounds.\n\n";


    }
};

class Frace : public Creature {
public:
    Frace(int diff) {
        this->species=11;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Frace";
        this->HP = this->MAX_HP=80;
        this->SKILL=0.35;
        this->DMG =33;
        this->type=4;
        this->AB = Ability("Freeze",3,"WEAKENING",1,1);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Enemy is unable to attack or evolve for next ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getDUR();
        SetConsoleTextAttribute(kon, 15);std::cout<<" rounds.\n\n";


    }
};

class Ganus : public Creature {
public:
    Ganus(int diff) {
        this->species=12;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Ganus";
        this->HP = this->MAX_HP=115;
        this->SKILL=0.20;
        this->DMG =47;
        this->type=4;
        this->AB = Ability("Icicle",2,"ATTACK",1.5,0);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"A hit dealing ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 12);std::cout<<"DMG";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of the basic attack\n";
    }
};


class Melly : public Creature {
public:
    Melly(int diff) {
        this->species=13;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Melly";
        this->HP = this->MAX_HP=120;
        this->SKILL=0.10;
        this->DMG =45;
        this->type=5;
        this->AB = Ability("Meltdown",3,"STRENGTHEN",0.5,3);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"Enemy's attacks deal ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of the normal";
        SetConsoleTextAttribute(kon, 12);std::cout<<"DMG\n";
    }
};

class Acillatem : public Creature {
public:
    Acillatem(int diff) {
        this->species=14;
        this->diff=diff;
        if(diff==1||diff==2){this->MAX_EXP=150;}else if(diff==0){this->MAX_EXP=200;}
        this->EXP =0;
        this->upgrades[0]=0;this->upgrades[1]=0;this->upgrades[2]=0;this->upgrades[3]=0;
        this->name = "Acillatem";
        this->HP = this->MAX_HP=148;
        this->SKILL=0.18;
        this->DMG =58;
        this->type=5;
        this->AB = Ability("Forging",2,"ATTACK",1.5,0);
    }
    void Power(Creature * enemy) override{
        AB.useUSE();
    }
    void powerdescription()override{
        this->Status();
        SetConsoleTextAttribute(kon, 15);std::cout<<"The Power - ";
        SetConsoleTextAttribute(kon, 14);std::cout<<AB.getNAME()<<std::endl;
        SetConsoleTextAttribute(kon, 15);std::cout<<"One powerful hit, having ";
        SetConsoleTextAttribute(kon, 14);std::cout<<"("<<AB.getPFORCE()*100<<"%)";
        SetConsoleTextAttribute(kon, 12);std::cout<<"DMG";
        SetConsoleTextAttribute(kon, 15);std::cout<<" of the basic attack\n";
    }
};



#endif //POKEMONY_CREATURE_H
