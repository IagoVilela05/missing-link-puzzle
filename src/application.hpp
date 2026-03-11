// Elo Maluco
// application.hpp

#ifndef __APPLICATION_HPP__
#define __APPLICATION_HPP__

#include <iostream>
#include <vector>
#include <string>
#include "tinyxml2.h"

using namespace std;

// Estrutura para armazenar os pais de cada estado durante a busca
struct StateInfo {
    uint64_t parent;
    uint8_t action;
};

class Application
{
public:
    Application(int argc, char** argv);
    ~Application(void);

    void draw();
    int loadXML_example(string filename);
    int exec();

private:
    int time;
    tinyxml2::XMLDocument doc;
    string input_filename;

    void Inicializa(int argc, char** argv);

    // Funções internas para manipulação e busca de estados
    bool is_solved(uint64_t state);
    uint64_t apply_action(uint64_t state, int action);
};

#endif