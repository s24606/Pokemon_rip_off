//
// Created by macie on 17.06.2022.
//

#ifndef POKEMONY_ABILITY_H
#define POKEMONY_ABILITY_H

/**
 * class Ability
 * class describing creatures powers
 */
class Ability{
private:
    std::string NAME;
    std::string CAT;//{WEAKENING,STRENGTHEN,ATTACK};
    int MAX_USES, USES, DUR,DUR_LEFT=0;
    double Pforce;
public:
    /**
     * Ability(std::string name,int uses,std::string cat,double force,int dur)
     * @param name - power's name
     * @param uses - how many times per round power can be used
     * @param cat   - power's category, deciding how upgrading the power would impact it
     * @param force - power's force
     * @param dur  - describes how many turns the power will affect player/enemy
     *
     */
    Ability(std::string name,int uses,std::string cat,double force,int dur){
        this->NAME=name;this->CAT=cat;this->USES=this->MAX_USES=uses;this->Pforce=force;this->DUR=dur;
    }

/**
 * void rest()
 * 'refills' power's uses after finished round
 */
    void rest(){USES=MAX_USES;}

    std::string getNAME(){return NAME;}
    int getUSES(){return USES;}
    int getMAX_USES(){return MAX_USES;}
    int getDUR(){return DUR;}
    double getPFORCE(){return Pforce;}

    void useUSE(){USES--;}

    void setUSES(int USES){this->USES=this->MAX_USES=USES;}
    void setDUR(int DUR){this->DUR=DUR;}
    void setPFORCE(double PFORCE){this->Pforce=PFORCE;}
    void increaseUSES(){MAX_USES++;USES++;}
    void increaseDUR(){DUR++;DUR_LEFT++;}
    void increasePFORCE(){Pforce*=1.2;}
    std::string getCAT(){return CAT;}
    void setforce(double upgradedforce){Pforce=upgradedforce;}

};
#endif //POKEMONY_ABILITY_H
