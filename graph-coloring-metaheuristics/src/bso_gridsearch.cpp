#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <unordered_set>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <chrono>
#include <unordered_map>




class TeeBuf : public std::streambuf {
    std::streambuf* sb1;
    std::streambuf* sb2;
public:
    TeeBuf(std::streambuf* buf1, std::streambuf* buf2) : sb1(buf1), sb2(buf2) {}
protected:
    int overflow(int c) override {
        if (c == EOF) return !EOF;
        int const r1 = sb1->sputc(c);
        int const r2 = sb2->sputc(c);
        return (r1 == EOF || r2 == EOF) ? EOF : c;
    }
    int sync() override {
        int const r1 = sb1->pubsync();
        int const r2 = sb2->pubsync();
        return (r1 == 0 && r2 == 0) ? 0 : -1;
    }
};


class GraphColoring {
public:
    int numVertices;
    std::vector<std::vector<int>> adjacencyMatrix;

    GraphColoring(int vertices) : numVertices(vertices), adjacencyMatrix(vertices, std::vector<int>(vertices, 0)) {}

    void addEdge(int u, int v) {
        adjacencyMatrix[u][v] = 1;
        adjacencyMatrix[v][u] = 1;
    }

    int countConflictsA(const std::vector<int>& colors) {
        int conflicts = 0;
        for (int i = 0; i < numVertices; ++i) {
            for (int j = i+1; j < numVertices; ++j) {
                if (adjacencyMatrix[i][j] && colors[i] == colors[j])
                    conflicts++;
            }
        }
        return conflicts;
    }

    int countConflictsB(const std::vector<int>& colors) {
        std::unordered_set<int> conflicted;
        for (int i = 0; i < numVertices; ++i) {
            for (int j=i+1;j<numVertices;j++) {
                if(i != j && adjacencyMatrix[i][j] == 1) {
                    if (colors[i] == colors[j]) {
                        conflicted.insert(i);
                        conflicted.insert(j);
                    }
                }
            }
        }
        return conflicted.size();
    }

    void printColors(std::vector<int>&colors) {
        std::cout << "Vertex  colors :\n";
        int maxColor = *std::max_element(colors.begin(), colors.end()) + 1;
        for (int color = 0; color < maxColor; ++color) {
            std::cout << "Color " << color << " -> Vertex : ";
            bool first = true;
            for (int i = 0; i < numVertices; ++i) {
                if (colors[i] == color) {
                    if (!first) {
                        std::cout << ", ";
                    }
                    std::cout << i;
                    first = false;
                }
            }
            std::cout << "\n";
        }
    }

    std::vector<int> welshPowellColoring() {
        std::vector<int> degree(numVertices);
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (adjacencyMatrix[i][j]) degree[i]++;
            }
        }

        std::vector<int> order(numVertices);
        for (int i = 0; i < numVertices; ++i) order[i] = i;

        std::sort(order.begin(), order.end(), [&](int a, int b) {
            return degree[a] > degree[b];
        });

        std::vector<int> result(numVertices, -1);
        int currentColor = 0;

        for (int i = 0; i < numVertices; ++i) {
            int u = order[i];
            if (result[u] != -1) continue;

            result[u] = currentColor;
            for (int j = i + 1; j < numVertices; ++j) {
                int v = order[j];
                if (result[v] == -1) {
                    bool canColor = true;
                    for (int k = 0; k < numVertices; ++k) {
                        if (adjacencyMatrix[v][k] && result[k] == currentColor) {
                            canColor = false;
                            break;
                        }
                    }
                    if (canColor) result[v] = currentColor;
                }
            }
            currentColor++;
        }

        return result;
    }
    
    std::vector<int> generateRandomSolution(int k) {
        std::vector<int> solution(numVertices);
        for (int i = 0; i < numVertices; ++i) {
            solution[i] = i;
        }
        return solution;
    }
};

struct Solution {
    std::vector<int> coloring;
    int fitness;
    int conflicts;
    
    

    Solution(int size) {
        coloring.resize(size,0);
    }

    void TrimSolution() {
        int maxColor = *std::max_element(coloring.begin(), coloring.end()) + 1;
        bool used ;
        for (int i = 0; i < maxColor; ++i) {
            used = false;
            for(int j = 0; j < coloring.size(); ++j) {
                if (coloring[j] == i) {
                    used =true;
                    break;
                }
            }
            if(!used){
                for (int j = 0; j < coloring.size(); ++j) {
                    if (coloring[j] > i) {
                        coloring[j]--;
                    }
                }
            }
        }
    }
    
    void evaluate(GraphColoring& graph) {
        conflicts = graph.countConflictsB(coloring);
        int usedColors = getUsedColorCount();
        int numVertices = graph.numVertices;
        fitness = -  numVertices* conflicts-usedColors;
    }

    Solution generateNeighbor(int k, int flips) {
        Solution neighbor = *this;

        for (int f = 0; f < flips; ++f) {
            int index = rand() % coloring.size();
            neighbor.coloring[index] = rand() % k;
        }
        return neighbor;
    }

    Solution generateNeighbor3(int k, int flips,GraphColoring& graph) {
       
        Solution neighbor = *this;
        std::unordered_map<int, int> conflicts= getconflictedvertex(graph);
        int fixed;
        int oldcolor;
        bool foundColor;
        int foundColorIndex;
        for (int f = 0; f < flips; ++f) {
            
            fixed = getKeyOfMaxValue(conflicts);
           
            oldcolor = neighbor.coloring[fixed];
            foundColor = false;
            bool canUse=true;
            for (int color = 0; color < k; ++color) {
                 canUse = true;
                for (int i = 0; i < graph.numVertices; ++i) {
                    if (graph.adjacencyMatrix[fixed][i] && neighbor.coloring[i] == color) {
                        canUse = false;
                        break;
                    }
                }
                if (canUse) {
                    neighbor.coloring[fixed] = color;
                    foundColor = true;
                    break;
                }
            }
            if (!foundColor) {
                neighbor.coloring[fixed] = k++;
            }
            modcon(conflicts,graph,fixed,oldcolor);
        }

        neighbor.evaluate(graph);
        return neighbor;
    }

    Solution generateNeighbor2(int k,int flips) {
        Solution neighbor = *this;
        std::unordered_map<int, int> colorFrequency;
        for (int color : neighbor.coloring) {
            colorFrequency[color]++;
        }
        int index;
        int oldColor, newColor;
        for(int f = 0; f < flips; ++f) {
             index = rand() % coloring.size();
             oldColor = neighbor.coloring[index];
             newColor = rand() % k;
            if(colorFrequency[oldColor]-1 != 0) {
                colorFrequency[oldColor]--;
                colorFrequency[newColor]++;
                neighbor.coloring[index] = newColor;
            } else {
                flips++;
            }
            
        }
        return neighbor; 
    }
    
    std::unordered_map<int,int> getconflictedvertex(GraphColoring& graph) {
        std::unordered_map<int,int> conflicted;
        for (int i = 0; i < graph.numVertices; ++i) {
            for (int j=i+1;j<graph.numVertices;j++) {
                if(i != j && graph.adjacencyMatrix[i][j] == 1) {
                    if (coloring[i] == coloring[j]) {
                        conflicted[i]++;
                        conflicted[j]++;
                    }
                }
            }
        }
        return conflicted;
    }
    
    void modcon(std::unordered_map<int,int>&conflicted,GraphColoring& graph,int fixed,int oldcolor) {
       for(int j=0;j<graph.numVertices;j++) {
            if(j != fixed && graph.adjacencyMatrix[fixed][j] == 1) {
                if(coloring[j] == oldcolor){
                conflicted[j]--;}
            }
        }
        conflicted[fixed] = 0;
    }


    Solution Correction(std::vector<int> colors,GraphColoring& graph) {
        Solution corrected(coloring.size());
        std::unordered_map<int, int> conflicts= getconflictedvertex(graph);
        int k = *std::max_element(colors.begin(), colors.end()) + 1;
        corrected.coloring = colors;
        int x = graph.countConflictsB(corrected.coloring);
        int fixed;
        int oldcolor;
        bool foundColor;
        while(x) {
            fixed = getKeyOfMaxValue(conflicts);
            oldcolor = corrected.coloring[fixed];
            foundColor = false;
            bool canUse=true;
            for (int color = 0; color < k; ++color) {
                 canUse = true;
                for (int neighbor = 0; neighbor < graph.numVertices; ++neighbor) {
                    if (graph.adjacencyMatrix[fixed][neighbor] && corrected.coloring[neighbor] == color) {
                        canUse = false;
                        break;
                    }
                }
                if (canUse) {
                    corrected.coloring[fixed] = color;
                    foundColor = true;
                    break;
                }
            }
            if (!foundColor) {
                corrected.coloring[fixed] = k++;
            }
            modcon(conflicts,graph,fixed,oldcolor);
            x = graph.countConflictsB(corrected.coloring);
        }
        corrected.evaluate(graph);
        return corrected; 
    }

    int getKeyOfMaxValue(const std::unordered_map<int, int>& map) {
        int maxKey = -1;
        int maxValue = std::numeric_limits<int>::min();
        for (const auto& pair : map) {
            if (pair.second > maxValue) {
                maxValue = pair.second;
                maxKey = pair.first;
            }
        }
        if(maxKey == -1) {
            return rand() % coloring.size();
        }else{
            return maxKey;
        }
       
    }

    int getUsedColorCount() const {
        std::unordered_set<int> uniqueColors(coloring.begin(), coloring.end());
        return uniqueColors.size();
    }
};

class BSO {
    int NbBees, MaxIter, MaxSteps, MaxChances, Flips, inFlips;
   
    GraphColoring& graph;
    std::list<std::vector<int>> tabooList;
    Solution Sbest;

public:
    BSO(GraphColoring& g, int nbBees, int iter, int steps, int chances, int flips, int inflips)
        : graph(g), NbBees(nbBees), MaxIter(iter), MaxSteps(steps), MaxChances(chances), Flips(flips), inFlips(inflips),Sbest(g.numVertices) {
        srand(time(0));
    }

    bool isValidCombination() {
        for (int i = 0; i < graph.numVertices; ++i) {
            for (int j = 0; j < graph.numVertices; ++j) {

                if ( i!=j && graph.adjacencyMatrix[i][j] == 1 && Sbest.coloring[i] == Sbest.coloring[j]) {
                    return false; 
                }
            }
        }
        return true; 
    }

    int distance(std::vector<int>& s1, std::vector<int>& s2) {
        int d = 0;
        for (int i = 0; i < s1.size(); ++i) {
            if (s1[i] != s2[i]) d++;
        }
        return d;
    }

    bool isTaboo(const std::vector<int>& c) {
        for (const auto& t : tabooList) {
            if (t == c) return true;
        }
        return false;
    }

    void addToTabuList(const std::vector<int>& solution) {
        tabooList.push_back(solution);
        if (tabooList.size() > 30) { 
            tabooList.pop_front();
        }
    }

    void run(int A) {
        Solution Sref(graph.numVertices);
        Sref.coloring = graph.generateRandomSolution(A);
        Sref.evaluate(graph);
        Sbest = Sref;
        int k = A;
        addToTabuList(Sref.coloring);
       
        int chancesLeft = MaxChances;
        Solution neighbor(graph.numVertices);
        Solution local(graph.numVertices);
        Solution Blocal(graph.numVertices);

        
       

        for (int iter = 0; iter < MaxIter; ++iter) {
            std::cout << "Trying with : " << k << "\n";
            std::vector<Solution> dance;

            for (int i = 0; i < NbBees; ++i) {
                
                neighbor = Sref.generateNeighbor3(k, Flips,graph); 
                neighbor.TrimSolution();
                neighbor.evaluate(graph);
                Blocal = neighbor;
                for (int step = 0; step < MaxSteps; ++step) {
                    local = neighbor.generateNeighbor3(k, inFlips,graph);
                    local.TrimSolution();
                    local.evaluate(graph);
                    if (local.fitness > Blocal.fitness) {
                        Blocal = local;
                    }
                }
                dance.push_back(Blocal);
            }

            auto best = *std::max_element(dance.begin(), dance.end(), [](const Solution& a, const Solution& b) {
                return a.fitness < b.fitness;
            });
            
            std::cout << "Best solution in dance: Conflicts: " << best.conflicts << " | Colors: " << best.getUsedColorCount() << "\n";
           

            if (!isTaboo(best.coloring)) {
                if (best.fitness > Sref.fitness) {
                    Sref = best;
                    chancesLeft = MaxChances;
                    addToTabuList(Sref.coloring);
                    
                    if((best.conflicts)==0&&(best.getUsedColorCount() < Sbest.getUsedColorCount())) {
                        Sbest = best;
                        std::cout << "New best solution found: Conflicts: " << Sbest.conflicts << " | Colors: " << Sbest.getUsedColorCount() << "\n";
                        k= Sbest.getUsedColorCount();
                    }
                } else {
                    chancesLeft--;
                    if (chancesLeft == 0) {
                        addToTabuList(Sref.coloring);
                        
                        bool found = false;
                        for (auto& candidate : dance) {
                            if (!isTaboo(candidate.coloring) && distance(candidate.coloring, Sref.coloring) > graph.numVertices / 4) {
                                Sref = candidate;
                                found = true;
                                break;
                            }
                        }
                        if (!found) {
                            Sref = Sref.generateNeighbor3(k, Flips * 2,graph);
                            Sref.TrimSolution();
                            Sref.evaluate(graph);
                            std::cout << "No candidate found, generating new solution\n";
                        }
                        Sref.evaluate(graph);
                        chancesLeft = MaxChances;
                    }
                }
            }else{
                chancesLeft--;
                if (chancesLeft == 0) {
                    addToTabuList(Sref.coloring);
                    
                    bool found = false;
                    for (auto& candidate : dance) {
                        if (!isTaboo(candidate.coloring) && distance(candidate.coloring, Sref.coloring) > graph.numVertices / 4) {
                            Sref = candidate;
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        Sref = Sref.generateNeighbor3(k, Flips * 2,graph);
                       
                        
                        std::cout << "No candidate found, generating new solution\n";
                    }
                    Sref.TrimSolution();
                    Sref.evaluate(graph);
                    chancesLeft = MaxChances;
                }
            }
            std::cout <<"Iter:"<< iter << " | Conflicts: " << Sref.conflicts << " | Colors: " << Sref.getUsedColorCount() << "\n";
        }
        std::cout << "Best solution found: Conflicts: " << Sbest.conflicts << " | Colors: " << Sbest.getUsedColorCount() << "\n";
        std::cout << "Best solution :\n";
        graph.printColors(Sbest.coloring);
        std::cout << "Best fitness: " << Sbest.fitness << "\n";
        std::cout << "is valid : " << isValidCombination() <<"\n";
        

        
    }

    

};

int main(){
   

    std::ofstream csv_time("gridbso.csv");
    csv_time << "bee,maxiter,steps,flips\n";

    for(int i =1;i<5;i++){
        std::ostringstream oss;
        oss << "./instances/test"<<i<<".csv";
        std::ifstream file(oss.str());
        if (!file.is_open()) {
            std::cerr << "Erreur d'ouverture du fichier CSV.\n";
            return 1;
        } 
        std::string line;
        int vertices = 0;
        std::cout << "Create graph:\n";
        if (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string tmp;
            std::getline(ss, tmp, ','); 
            std::getline(ss, tmp, ','); 
            vertices = std::stoi(tmp);
        }
        GraphColoring graph(vertices);

        while (std::getline(file, line)) {
        size_t comma = line.find(',');
        if (comma == std::string::npos) continue;
        int u = std::stoi(line.substr(0, comma)) - 1;
        int v = std::stoi(line.substr(comma + 1)) - 1;
        if (u >= 0 && v >= 0 && u < vertices && v < vertices) {
            graph.addEdge(u, v);
        }
    }
    std::cout << "Graph created:\n";
    
        file.close();
        oss << "gridbsoBso"<<i<<".log";

        std::ofstream logfile(oss.str());
        TeeBuf teebuf(std::cout.rdbuf(), logfile.rdbuf());
        std::ostream teeStream(&teebuf);
        std::streambuf* old_cout = std::cout.rdbuf(teeStream.rdbuf());
        
       




        Solution Sref(graph.numVertices);
        Sref.coloring = graph.welshPowellColoring();
        Sref.evaluate(graph);
        Sref.TrimSolution();
        std::cout << "Initial solution : " << Sref.conflicts << " : "  <<Sref.getUsedColorCount() <<"\n";
       
                // Supposons que tu veux tester différents paramètres pour BSO
        std::vector<int> beeN_values = {1, 3, 5};
        std::vector<int> iterN_values = {200,500};
        std::vector<int> stepsN_values = {5, 10};
        std::vector<int> chanceN_values = {3, 5,10};
        std::vector<int> filps_values = {2, 3};
        
        for (int beeN : beeN_values) {
            for (int iterN : iterN_values) {
                for (int stepsN : stepsN_values) {
                    for (int chanceN : chanceN_values) {
                        for (int filps : filps_values) {
                            BSO bso(graph, beeN, iterN, stepsN, chanceN, filps,1);
                            bso.run(graph.numVertices);
                            csv_time << beeN << "," << iterN << "," << stepsN << "," << filps << "\n";
                        }
                    }
                }
            }
        }
        std::cout.rdbuf(old_cout);
        logfile.close();
    }
    csv_time.close();

    return 0;
}
