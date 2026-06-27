//
// Created by macie on 17.06.2022.
//
#include <iostream>
#include <windows.h>

#ifndef POKEMONY_TITLE_H
#define POKEMONY_TITLE_H
void Titlescreen(){
    HANDLE kon = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(kon, 15);
    std::cout<<"\nWelcome to...\n\n";
    SetConsoleTextAttribute(kon, 11);

    std::cout<<"dMMMMMP dMP .aMMMMP dMP dMP dMMMMMMP dMP dMMMMb  .aMMMMP        .dMMMb  dMMMMb  .aMMMb  .aMMMb  dMMMMMP\n";
    std::cout<<"dMP     amr dMP'    dMP dMP    dMP   amr dMP dMP dMP'           dMP' VP dMP.dMP dMP'dMP dMP'VMP dMP\n";
    std::cout<<"dMMMP   dMP dMP MMP dMMMMMP    dMP   dMP dMP dMP dMP MMP         VMMMb  dMMMMP' dMMMMMP dMP     dMMMP\n";
    std::cout<<"dMP     dMP dMP.dMP dMP dMP    dMP   dMP dMP dMP dMP.dMP        dP .dMP dMP     dMP dMP dMP.aMP dMP\n";
    std::cout<<"dMP     dMP  VMMMP' dMP dMP    dMP   dMP dMP dMP  VMMMP'         VMMMP' dMP     dMP dMP  VMMMP' dMMMMMP\n\n";
    std::cout<<".aMMMb  dMMMMb  dMMMMMP .aMMMb dMMMMMMP dMP dMP dMMMMb  dMMMMMP .dMMMb\n";
    std::cout<<"dMP'VMP dMP.dMP dMP     dMP'dMP   dMP   dMP dMP dMP.dMP dMP     dMP' VP\n";
    std::cout<<"dMP     dMMMMK' dMMMP   dMMMMMP   dMP   dMP dMP dMMMMK'' dMMMP    VMMMb\n";
    std::cout<<"dMP.aMP dMP'AMF dMP     dMP dMP   dMP   dMP.aMP dMP'AMF dMP     dP .dMP\n";
    std::cout<<" VMMMP' dMP dMP dMMMMMP dMP dMP   dMP    VMMMP' dMP dMP dMMMMMP  VMMMP'\n";
    SetConsoleTextAttribute(kon, 10);
    std::cout<<"                                             8          8    8                        w                      (TM)\n";
    std::cout<<".d8b .d8b. 8d8b.d8b. 8d8b.d8b. .d88 8d8b. .d88 .d88b .d88    88b. Yb  dP    8d8b.d8b. w 8d8b. .d8b. 8d8b d88b\n";
    std::cout<<"8    8' .8 8P Y8P Y8 8P Y8P Y8 8  8 8P Y8 8  8 8.dP' 8  8    8  8  YbdP     8P Y8P Y8 8 8P Y8 8' .8 8P   `Yb.\n";
    std::cout<<"`Y8P `Y8P' 8   8   8 8   8   8 `Y88 8   8 `Y88 `Y88P `Y88    88P'   dP      8   8   8 8 8   8 `Y8P' 8    Y88P\n";
    std::cout<<"                                                                   dP\n";




}
#endif //POKEMONY_TITLE_H
