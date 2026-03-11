// Elo Maluco
// application.cpp

#include <stdlib.h>
#include <stdio.h>
#include <unordered_map>
#include <queue>
#include <algorithm>

#include "application.hpp"

using namespace std;

Application::Application(int argc, char** argv)
{
    Inicializa(argc, argv);
}

Application::~Application()
{
}

void Application::Inicializa(int argc, char** argv)
{   
    time = 0;
    // Se passar o nome do arquivo via linha de comando, ele utiliza; senão, usa um padrão.
    if (argc > 1) {
        input_filename = argv[1];
    } else {
        input_filename = "EloMaluco_estadoAtual_exemplo.xml";
    }
}

void Application::draw()
{
     // Apresenta o estado atual do jogo
}

int Application::loadXML_example(string filename)
{
    doc.LoadFile(filename.c_str());
    return doc.ErrorID();
}

// Verifica se o estado é uma solução
bool Application::is_solved(uint64_t state) {
    for (int c = 0; c < 4; ++c) {
        int col_color = -1;
        for (int r = 0; r < 4; ++r) {
            int id = (state >> ((r * 4 + c) * 4)) & 0xF;
            if (id == 0) continue; // Pula o espaço vazio (vzo)

            int color = (id - 1) / 3;
            int part = (id - 1) % 3;

            // Checa a validação da linha (s=0, m=1, i=2)
            int expected_part = (r == 0) ? 0 : ((r == 3) ? 2 : 1);
            if (part != expected_part) return false;

            // Checa a validação da cor
            if (col_color == -1) {
                col_color = color;
            } else if (color != col_color) {
                return false;
            }
        }
    }
    return true;
}

// Aplica as ações conforme Tabela 2 do projeto
uint64_t Application::apply_action(uint64_t state, int action) {
    uint64_t new_state = state;
    
    if (action == 0) { // rsd: Rotacionar parte superior para a direita
        uint64_t row0 = state & 0xFFFF;
        uint64_t new_row0 = ((row0 >> 4) | (row0 << 12)) & 0xFFFF;
        new_state = (state & ~0xFFFFULL) | new_row0;
    } else if (action == 1) { // rse: Rotacionar parte superior para a esquerda
        uint64_t row0 = state & 0xFFFF;
        uint64_t new_row0 = ((row0 << 4) | (row0 >> 12)) & 0xFFFF;
        new_state = (state & ~0xFFFFULL) | new_row0;
    } else if (action == 2) { // rid: Rotacionar parte inferior para a direita
        uint64_t row3 = (state >> 48) & 0xFFFF;
        uint64_t new_row3 = ((row3 >> 4) | (row3 << 12)) & 0xFFFF;
        new_state = (state & ~(0xFFFFULL << 48)) | (new_row3 << 48);
    } else if (action == 3) { // rie: Rotacionar parte inferior para a esquerda
        uint64_t row3 = (state >> 48) & 0xFFFF;
        uint64_t new_row3 = ((row3 << 4) | (row3 >> 12)) & 0xFFFF;
        new_state = (state & ~(0xFFFFULL << 48)) | (new_row3 << 48);
    } else if (action == 4) { // mfc: Mover face abaixo da vazia para cima
        int empty_idx = -1;
        for(int i = 0; i < 16; ++i) {
            if (((state >> (i * 4)) & 0xF) == 0) { empty_idx = i; break; }
        }
        if (empty_idx < 12) { // Se não estiver na última linha
            int below_idx = empty_idx + 4;
            uint64_t below_val = (state >> (below_idx * 4)) & 0xF;
            new_state &= ~(0xFULL << (below_idx * 4));     // Limpa a célula de baixo
            new_state |= (below_val << (empty_idx * 4));   // Coloca na antiga vazia
        }
    } else if (action == 5) { // mfb: Mover face acima da vazia para baixo
        int empty_idx = -1;
        for(int i = 0; i < 16; ++i) {
            if (((state >> (i * 4)) & 0xF) == 0) { empty_idx = i; break; }
        }
        if (empty_idx >= 4) { // Se não estiver na primeira linha
            int above_idx = empty_idx - 4;
            uint64_t above_val = (state >> (above_idx * 4)) & 0xF;
            new_state &= ~(0xFULL << (above_idx * 4));     // Limpa a célula de cima
            new_state |= (above_val << (empty_idx * 4));   // Coloca na antiga vazia
        }
    }
    return new_state;
}

int Application::exec()
{
    cout << "Carregando arquivo: " << input_filename << "..." << endl;
    int errorID = loadXML_example(input_filename);
        
    if(errorID) {
        cout << "Ocorreu um erro na leitura do arquivo (Erro: " << errorID << ")." << endl;
        return -1;
    }
    cout << "Arquivo XML carregado com sucesso." << endl;

    tinyxml2::XMLElement* root = doc.FirstChildElement("EloMaluco");
    if(!root) return -1;
    tinyxml2::XMLElement* estado = root->FirstChildElement("EstadoAtual");
    if(!estado) return -1;

    // Converte os nomes de cor para IDs (4 bits)
    unordered_map<string, int> color_map;
    int next_color = 0;
    uint64_t start_state = 0;

    int r = 0;
    for(auto row = estado->FirstChildElement("row"); row; row = row->NextSiblingElement("row")) {
        int c = 0;
        for(auto col = row->FirstChildElement("col"); col; col = col->NextSiblingElement("col")) {
            string val = col->GetText();
            int id = 0;
            if(val != "vzo" && val != "VZO") {
                string color = val.substr(0, 2);
                char part = val[2];
                if(color_map.find(color) == color_map.end()) {
                    color_map[color] = next_color++;
                }
                int c_id = color_map[color];
                int p_id = 0;
                if(part == 's') p_id = 0;
                else if(part == 'm') p_id = 1;
                else if(part == 'i') p_id = 2;
                id = 1 + c_id * 3 + p_id;
            }
            start_state |= ((uint64_t)id << ((r * 4 + c) * 4));
            c++;
        }
        r++;
    }

    // Algoritmo de Busca (BFS)
    unordered_map<uint64_t, StateInfo> visited;
    queue<uint64_t> q;

    q.push(start_state);
    visited[start_state] = {start_state, 255};

    uint64_t final_state = start_state;
    bool found = false;

    cout << "Iniciando busca pelo caminho da solucao..." << endl;

    while(!q.empty()) {
        uint64_t curr = q.front();
        q.pop();

        if(is_solved(curr)) {
            final_state = curr;
            found = true;
            break;
        }

        // Gera as transicoes de estado (6 acoes)
        for(int a = 0; a < 6; ++a) {
            uint64_t next_s = apply_action(curr, a);
            // Verifica se o estado eh novo e eh aplicavel
            if(next_s != curr && visited.find(next_s) == visited.end()) {
                visited[next_s] = {curr, (uint8_t)a};
                q.push(next_s);
            }
        }
    }

    // Saida e reconstrucao do arquivo XML
    if(found) {
        vector<string> action_names = {"rsd", "rse", "rid", "rie", "mfc", "mfb"};
        vector<string> path;

        uint64_t curr = final_state;
        while(curr != start_state) {
            StateInfo info = visited[curr];
            path.push_back(action_names[info.action]);
            curr = info.parent;
        }
        reverse(path.begin(), path.end());

        cout << "\nSOLUCAO ENCONTRADA (" << path.size() << " passos)!" << endl;
        for (const string& step : path) {
            cout << step << " ";
        }
        cout << "\n\nGerando arquivo de saida..." << endl;

        // Cria o XML de saida conforme o escopo do projeto
        tinyxml2::XMLDocument outDoc;
        outDoc.InsertEndChild(outDoc.NewDeclaration("xml version=\"1.0\" encoding=\"UTF-8\""));
        tinyxml2::XMLElement* rootOut = outDoc.NewElement("EloMaluco");
        outDoc.InsertEndChild(rootOut);

        // Copia estado inicial
        rootOut->InsertEndChild(estado->DeepClone(&outDoc));

        // Cria e popula bloco de acoes
        tinyxml2::XMLElement* acoesOut = outDoc.NewElement("Acoes");
        rootOut->InsertEndChild(acoesOut);

        for(const string& a : path) {
            tinyxml2::XMLElement* acao = outDoc.NewElement("acao");
            acao->SetText(a.c_str());
            acoesOut->InsertEndChild(acao);
        }

        outDoc.SaveFile("EloMaluco_Solucao.xml");
        cout << "Arquivo 'EloMaluco_Solucao.xml' foi salvo com o percurso realizado com sucesso!" << endl;
    } else {
        cout << "O espaco de busca foi exaurido. Nenhuma solucao eh possivel a partir desse cenario." << endl;
    }

    return 0;
}