#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <chrono>
#include <map>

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
private:
    int numVertices; 
    std::vector<std::vector<int>> adjacencyMatrix; 
    std::vector<int> colors;
   
    

public:
   
    GraphColoring(int vertices) : numVertices(vertices), adjacencyMatrix(vertices, std::vector<int>(vertices, 0)), colors(vertices, 0){}

   
    void addEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= numVertices || v >= numVertices) {
            throw std::out_of_range("Invalid vertex index");
        }
        adjacencyMatrix[u][v] = 1;
        adjacencyMatrix[v][u] = 1; 
    }

    void printColors() {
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
    //obsolete 
    void NextCombination(int NombreCouleur){
        int degree = NombreCouleur-1;
        bool contagion = true;
        int i = 0;
        while(i < numVertices && contagion) {
            if (colors[i] == degree) {
                colors[i] = 0;
            } else {
                colors[i]++;
                contagion = false;
            }
            i++;
        }

    }

    bool isValidCombination() {
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {

                if ( i!=j && adjacencyMatrix[i][j] == 1 && colors[i] == colors[j]) {
                    return false; 
                }
            }
        }
        return true; 
    }

    int g(){

        for(int i=0;i<numVertices;i++){
            if(colors[i] != 0){
                return 1; 
            }  
        }
        return 0;
    }
 
    int findBestColoring(){
        int degree = 1;
        int combinaison =0;
        resetColors();
        while (degree <= numVertices) {
            while (true) {
                std::cout << "Combination :" << combinaison << "\n";
                combinaison++;
                if (isValidCombination()) {
                    printColors();
                    return degree; 
                }

                NextCombination(degree);
                if (g() == 0) {
                    break; 
                }
            }
            degree++;
            resetColors();
        }
    }
    //obsolete
    bool allColored(){
        for(int i=0;i<numVertices;i++){
            if(colors[i] == -1){
                return false; 
            }  
        }
        return true;
    }
    
    void resetColors() {
        std::fill(colors.begin(), colors.end(), 0);
    }
   
    int degSat(int vertex) {
        std::map<int,int> colorCount;
        int degree = 0;
        for (int i = 0; i < numVertices; ++i) {
            if (adjacencyMatrix[vertex][i] == 1 && colors[i] != -1) {
                colorCount[colors[i]]++;
            }
        }
        return colorCount.size();
    }

    int deg(int vertex) {
        int degree = 0;
        for (int i = 0; i < numVertices; ++i) {
            if (adjacencyMatrix[vertex][i] == 1) {
                degree++;
            }
        }
        return degree;
    }

    int findDsatVertex() {
        int vertex = -1;
        int maxDegreeSature = -1;
        for (int i = 0; i < numVertices; ++i) {
            if (colors[i] == -1) {
                int degree = degSat(i);
                if (vertex == -1 || degree > maxDegreeSature || 
                    (degree == maxDegreeSature && deg(i) > deg(vertex))) {
                    vertex = i;
                    maxDegreeSature = degree;
                }
            }
        }
        return vertex;
    }
    
    int findMaxDegreeVertex() {
        int vertex = -1;
        int maxDegree = -1;
        for (int i = 0; i < numVertices; ++i) {
                int degree = deg(i);
                if (vertex == -1 || degree > maxDegree) {
                    vertex = i;
                    maxDegree = degree;
                }
        }
        return vertex;
    }
    
    bool isColorValidBacktracking(int vertex, int color) {
        for (int i = 0; i < numVertices; ++i) {
            if (adjacencyMatrix[vertex][i] == 1 && colors[i] == color) {
                return false;
            }
        }
        return true;
    }
    
    void dispcoloradd(int color,int vertex,std::vector<std::vector<int>>&dispcolor){
       for(int i = 0; i < numVertices; ++i){
            if (adjacencyMatrix[vertex][i] == 1 && colors[i] == -1) {
                dispcolor[i][color] = 0;
            }
        }

    }
    
    void dispcolorremove(int color,int vertex,std::vector<std::vector<int>>&dispcolor){
        for(int i = 0; i < numVertices; ++i){
            if (adjacencyMatrix[vertex][i] == 1 && colors[i] == -1) {
                if(isColorValidBacktracking(i,color)){
                    dispcolor[i][color] = 1;
                }
            }
        }
    }
    
    int SumCol(const std::vector<std::vector<int>>&mat, int ligne) {
        int somme = 0;
        for (int val : mat[ligne]) {
            somme += val;
        }
        return somme;
    }
    
    bool solveBacktracking(int vertex,int* Stepcount,int* k,std::vector<std::vector<int>>&dispcolor) {
        if (allColored()) {
            std::cout <<"Found in Step :" << *Stepcount <<"\t achievement " << (static_cast<double>(*k-1)/numVertices)*100<<"% \n" ;
            return true; }
            //opti
            colors[vertex] = 0;
            int NextVertex = findDsatVertex();
            colors[vertex] = -1;
            //opti
        for(int color=0;color<dispcolor[0].size();color++){
        if (dispcolor[vertex][color] == 1) {
            std::cout <<"Step :" << *Stepcount <<"\t achievement " << (static_cast<double>(*k)/numVertices)*100<<"% \n" ;
            *Stepcount= *Stepcount + 1;
            
            if (isFutureColorValid(vertex, color,dispcolor)) {
               
                *k = *k + 1;
                if (solveBacktracking(NextVertex,Stepcount,k,dispcolor)) return true;
                colors[vertex] = -1;
                dispcolorremove(color,vertex,dispcolor);
                *k = *k - 1;
            }else{
                colors[vertex] = -1;
                dispcolorremove(color,vertex,dispcolor);
            }
        }}
        return false;
    }

    bool isFutureColorValid(int vertex,int color,std::vector<std::vector<int>>&dispcolor){
        colors[vertex] = color;
        dispcoloradd(color,vertex,dispcolor);
        for(int i = 0; i < numVertices; ++i){
            if (adjacencyMatrix[vertex][i] == 1 && colors[i] == -1) {
                if(SumCol(dispcolor,i) == 0){
                    return false;
                }
            }
        }
        return true;
    }
    
    void colorGraphBacktracking() {
        int tcolor=1;
        int x=1;
        int Stepcount = 1;
        bool notfound = true;
        int firstVertex = findMaxDegreeVertex();
        while ( tcolor <= numVertices&&notfound) {
            std::fill(colors.begin(), colors.end(), -1);
            std::cout << "Trying with " << tcolor << " colors\n";
            std::vector<std::vector<int>> dispcolor(numVertices,std::vector<int>(tcolor,1));
            if (solveBacktracking(firstVertex,&Stepcount,&x,dispcolor)) {
                notfound = false;
                printColors();
                return;
            }
            tcolor++;
        }
        
    }

};

int main() {
    std::ofstream csv_time("timings.csv");
    csv_time << "test,time_backtracking,time_all\n";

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
        oss << "logs"<<i<<".log";

        std::ofstream logfile(oss.str());
        TeeBuf teebuf(std::cout.rdbuf(), logfile.rdbuf());
        std::ostream teeStream(&teebuf);
        std::streambuf* old_cout = std::cout.rdbuf(teeStream.rdbuf());




       auto start = std::chrono::high_resolution_clock::now();
       graph.colorGraphBacktracking();
       auto end = std::chrono::high_resolution_clock::now();
       auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

      csv_time << "test" << i << ":" << duration <<"\n";

        std::cout.rdbuf(old_cout);
        logfile.close();
    }
        csv_time.close();
        std::cout << "Results saved to timings.csv\n";
    
    

    return 0;
}