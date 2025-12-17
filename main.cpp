/*
 * ╔═════════════════════════════════════════════════════════════════════════════════════════════════════════╗
 * ║  ПРОГРАММА ДЛЯ РАБОТЫ С ОРИЕНТИРОВАННЫМИ ГРАФАМИ                                                        ║
 * ╠═════════════════════════════════════════════════════════════════════════════════════════════════════════╣
 * ║  Автор:   Батыр                                                                                         ║
 * ║  Группа:  ИКБО-30-24                                                                                    ║
 * ║  Курс:    Проектирование и разработка сред и приложений дополненной и виртуальной реальностей           ║
 * ║  Дисциплина: Структуры и алгоритмы обработки данных                                                     ║
 * ║  Дата:    Декабрь 2025                                                                                  ║
 * ╠═════════════════════════════════════════════════════════════════════════════════════════════════════════╣
 * ║  Задание:                                                                                               ║
 * ║  1. Найти сильно связные компоненты графа (Косарайю)                                                    ║
 * ║  2. Построить матрицу достижимости (Уоршалл)                                                            ║
 * ╚═════════════════════════════════════════════════════════════════════════════════════════════════════════╝
 */

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <iomanip>
#include <random>
#include <ctime>

using namespace std;

// Структура ребра
struct Edge {
    int from;
    int to;

    Edge(int f, int t) : from(f), to(t) {}
};

class Graph {
private:
    int vertices;
    vector<Edge> edgeList;  // Основное представление - перечень рёбер

    // Вспомогательные методы для алгоритма Косарайю
    vector<vector<int>> buildAdjList() const;
    void DFS1(int v, const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& Stack);
    void DFS2(int v, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& component);
    vector<vector<int>> getTransposedAdjList() const;

public:
    Graph(int V);

    // Основные операции
    void addEdge(int from, int to);
    void removeEdge(int from, int to);

    // Вывод графа
    void displayEdgeList() const;
    void displayAdjList() const;

    // Алгоритмы задачи
    vector<vector<int>> findStronglyConnectedComponents();
    vector<vector<int>> warshallReachabilityMatrix();

    // Ввод и генерация
    void inputGraph();
    void generateRandomGraph(int numEdges, int seed = -1);

    // Дополнительные методы
    int getVerticesCount() const { return vertices; }
    int getEdgesCount() const { return edgeList.size(); }
};

Graph::Graph(int V) : vertices(V) {}

void Graph::addEdge(int from, int to) {
    if (from < 0 || from >= vertices || to < 0 || to >= vertices) {
        cout << "⚠ Ошибка: неверные индексы вершин!" << endl;
        return;
    }

    // Проверка на дубликаты
    for (const auto& edge : edgeList) {
        if (edge.from == from && edge.to == to) {
            cout << "⚠ Ребро уже существует!" << endl;
            return;
        }
    }

    edgeList.push_back(Edge(from, to));
}

void Graph::removeEdge(int from, int to) {
    for (auto it = edgeList.begin(); it != edgeList.end(); ++it) {
        if (it->from == from && it->to == to) {
            edgeList.erase(it);
            cout << "✓ Ребро " << (from+1) << "→" << (to+1) << " удалено" << endl;
            return;
        }
    }
    cout << "⚠ Ребро не найдено!" << endl;
}

void Graph::displayEdgeList() const {
    cout << "\n═══════════════════════════════════════" << endl;
    cout << "       ГРАФ (Перечень рёбер)" << endl;
    cout << "═══════════════════════════════════════" << endl;
    cout << "Вершин: " << vertices << ", Рёбер: " << edgeList.size() << endl;
    cout << "───────────────────────────────────────" << endl;

    if (edgeList.empty()) {
        cout << "Граф пуст (нет рёбер)" << endl;
    } else {
        for (size_t i = 0; i < edgeList.size(); i++) {
            cout << setw(3) << (i+1) << ". "
                 << setw(2) << (edgeList[i].from + 1) << " → "
                 << setw(2) << (edgeList[i].to + 1) << endl;
        }
    }
    cout << "═══════════════════════════════════════\n" << endl;
}

void Graph::displayAdjList() const {
    cout << "\n═══════════════════════════════════════" << endl;
    cout << "    ГРАФ (Списки смежных вершин)" << endl;
    cout << "═══════════════════════════════════════" << endl;

    // Строим список смежности из перечня рёбер
    vector<vector<int>> adjList = buildAdjList();

    for (int i = 0; i < vertices; i++) {
        cout << "Вершина " << setw(2) << (i + 1) << " → ";
        if (adjList[i].empty()) {
            cout << "∅";
        } else {
            for (size_t j = 0; j < adjList[i].size(); j++) {
                cout << (adjList[i][j] + 1);
                if (j < adjList[i].size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
    cout << "═══════════════════════════════════════\n" << endl;
}

void Graph::inputGraph() {
    cout << "\n╔════════════════════════════════════╗" << endl;
    cout << "║     ВВОД ГРАФА С КЛАВИАТУРЫ       ║" << endl;
    cout << "╚════════════════════════════════════╝" << endl;

    int numEdges;
    cout << "\nВведите количество рёбер: ";
    cin >> numEdges;

    cout << "\nВведите рёбра в формате: откуда куда" << endl;
    cout << "(нумерация вершин от 1 до " << vertices << ")" << endl;
    cout << "────────────────────────────────────" << endl;

    for (int i = 0; i < numEdges; i++) {
        int from, to;
        cout << "Ребро " << (i + 1) << ": ";
        cin >> from >> to;

        if (from < 1 || from > vertices || to < 1 || to > vertices) {
            cout << "⚠ Ошибка: вершины должны быть от 1 до " << vertices << endl;
            i--;
            continue;
        }

        addEdge(from - 1, to - 1);
    }

    cout << "\n✓ Граф создан! Всего рёбер: " << edgeList.size() << endl;
}

void Graph::generateRandomGraph(int numEdges, int seed) {
    cout << "\n╔════════════════════════════════════╗" << endl;
    cout << "║   ГЕНЕРАЦИЯ СЛУЧАЙНОГО ГРАФА      ║" << endl;
    cout << "╚════════════════════════════════════╝" << endl;

    mt19937 rng;
    if (seed == -1) {
        rng.seed(time(nullptr));
    } else {
        rng.seed(seed);
    }

    uniform_int_distribution<int> dist(0, vertices - 1);

    int maxEdges = vertices * vertices;
    if (numEdges > maxEdges) {
        numEdges = maxEdges;
    }

    cout << "Параметры: V=" << vertices << ", E=" << numEdges;
    if (seed != -1) cout << ", seed=" << seed;
    cout << endl;

    int added = 0;
    int attempts = 0;
    int maxAttempts = numEdges * 100;

    while (added < numEdges && attempts < maxAttempts) {
        attempts++;
        int from = dist(rng);
        int to = dist(rng);

        // Проверка на дубликаты
        bool exists = false;
        for (const auto& edge : edgeList) {
            if (edge.from == from && edge.to == to) {
                exists = true;
                break;
            }
        }

        if (!exists) {
            edgeList.push_back(Edge(from, to));
            added++;
        }
    }

    cout << "✓ Сгенерировано рёбер: " << added << endl;
    cout << "Плотность: " << fixed << setprecision(1)
         << (100.0 * added / maxEdges) << "%" << endl;
}

// Построение списка смежности из перечня рёбер
vector<vector<int>> Graph::buildAdjList() const {
    vector<vector<int>> adjList(vertices);
    for (const auto& edge : edgeList) {
        adjList[edge.from].push_back(edge.to);
    }
    return adjList;
}

// Построение транспонированного списка смежности
vector<vector<int>> Graph::getTransposedAdjList() const {
    vector<vector<int>> transposed(vertices);
    for (const auto& edge : edgeList) {
        transposed[edge.to].push_back(edge.from);  // Разворот рёбер
    }
    return transposed;
}

// DFS для первого прохода (Косарайю)
void Graph::DFS1(int v, const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& Stack) {
    visited[v] = true;

    for (int u : adj[v]) {
        if (!visited[u]) {
            DFS1(u, adj, visited, Stack);
        }
    }

    Stack.push(v);
}

// DFS для второго прохода (Косарайю)
void Graph::DFS2(int v, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& component) {
    visited[v] = true;
    component.push_back(v);

    for (int u : adj[v]) {
        if (!visited[u]) {
            DFS2(u, adj, visited, component);
        }
    }
}

// Алгоритм Косарайю для поиска сильно связных компонент
vector<vector<int>> Graph::findStronglyConnectedComponents() {
    vector<vector<int>> adjList = buildAdjList();
    stack<int> Stack;
    vector<bool> visited(vertices, false);

    // Шаг 1: Первый DFS для определения порядка завершения
    for (int i = 0; i < vertices; i++) {
        if (!visited[i]) {
            DFS1(i, adjList, visited, Stack);
        }
    }

    // Шаг 2: Получаем транспонированный граф
    vector<vector<int>> transposed = getTransposedAdjList();

    // Шаг 3: Второй DFS на транспонированном графе
    fill(visited.begin(), visited.end(), false);
    vector<vector<int>> components;

    while (!Stack.empty()) {
        int v = Stack.top();
        Stack.pop();

        if (!visited[v]) {
            vector<int> component;
            DFS2(v, transposed, visited, component);
            sort(component.begin(), component.end());
            components.push_back(component);
        }
    }

    return components;
}

// Алгоритм Уоршалла для построения матрицы достижимости
vector<vector<int>> Graph::warshallReachabilityMatrix() {
    // Инициализация матрицы достижимости
    vector<vector<int>> reach(vertices, vector<int>(vertices, 0));

    // Заполняем начальные значения из рёбер
    for (const auto& edge : edgeList) {
        reach[edge.from][edge.to] = 1;
    }

    // Диагональ - каждая вершина достижима из себя
    for (int i = 0; i < vertices; i++) {
        reach[i][i] = 1;
    }

    // Алгоритм Уоршалла
    for (int k = 0; k < vertices; k++) {
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++) {
                reach[i][j] = reach[i][j] || (reach[i][k] && reach[k][j]);
            }
        }
    }

    return reach;
}

// ════════════════════════════════════════════════════════════
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ ВЫВОДА
// ════════════════════════════════════════════════════════════

void displaySCC(const vector<vector<int>>& components) {
    cout << "\n╔══════════════════════════════════════════╗" << endl;
    cout << "║   СИЛЬНО СВЯЗНЫЕ КОМПОНЕНТЫ             ║" << endl;
    cout << "╚══════════════════════════════════════════╝" << endl;

    cout << "\nНайдено компонент: " << components.size() << endl;
    cout << "──────────────────────────────────────────" << endl;

    for (size_t i = 0; i < components.size(); i++) {
        cout << "ССК " << (i + 1) << ": { ";
        for (size_t j = 0; j < components[i].size(); j++) {
            cout << (components[i][j] + 1);
            if (j < components[i].size() - 1) cout << ", ";
        }
        cout << " }" << endl;
    }
    cout << "──────────────────────────────────────────\n" << endl;
}

void displayReachabilityMatrix(const vector<vector<int>>& matrix) {
    cout << "\n╔══════════════════════════════════════════╗" << endl;
    cout << "║   МАТРИЦА ДОСТИЖИМОСТИ (Уоршалл)        ║" << endl;
    cout << "╚══════════════════════════════════════════╝" << endl;

    int n = matrix.size();

    cout << "\n   ";
    for (int i = 0; i < n; i++) {
        cout << setw(3) << (i + 1);
    }
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << setw(2) << (i + 1) << " ";
        for (int j = 0; j < n; j++) {
            cout << setw(3) << matrix[i][j];
        }
        cout << endl;
    }

    cout << "\n1 = достижима, 0 = недостижима" << endl;
    cout << "──────────────────────────────────────────\n" << endl;
}

// ════════════════════════════════════════════════════════════
// ТЕСТОВЫЕ ГРАФЫ
// ════════════════════════════════════════════════════════════

void loadTestGraph(Graph& g) {
    // Граф с картинки
    cout << "\n✓ Загрузка тестового графа с картинки..." << endl;

    g.addEdge(0, 2);   // 1 -> 3
    g.addEdge(0, 3);   // 1 -> 4
    g.addEdge(1, 0);   // 2 -> 1
    g.addEdge(1, 2);   // 2 -> 3
    g.addEdge(2, 1);   // 3 -> 2
    g.addEdge(2, 4);   // 3 -> 5
    g.addEdge(3, 0);   // 4 -> 1
    g.addEdge(3, 2);   // 4 -> 3
    g.addEdge(3, 4);   // 4 -> 5
    g.addEdge(4, 3);   // 5 -> 4
    g.addEdge(4, 5);   // 5 -> 6
    g.addEdge(4, 6);   // 5 -> 7
    g.addEdge(4, 8);   // 5 -> 9
    g.addEdge(5, 4);   // 6 -> 5
    g.addEdge(5, 6);   // 6 -> 7
    g.addEdge(6, 5);   // 7 -> 6
    g.addEdge(6, 7);   // 7 -> 8
    g.addEdge(7, 4);   // 8 -> 5
    g.addEdge(7, 9);   // 8 -> 10
    g.addEdge(8, 4);   // 9 -> 5
    g.addEdge(8, 9);   // 9 -> 10
    g.addEdge(9, 8);   // 10 -> 9

    cout << "✓ Загружено рёбер: " << g.getEdgesCount() << endl;
}

// ════════════════════════════════════════════════════════════
// МЕНЮ ПРОГРАММЫ
// ════════════════════════════════════════════════════════════

void printMenu() {
    cout << "\n╔════════════════════════════════════════╗" << endl;
    cout << "║            МЕНЮ ПРОГРАММЫ             ║" << endl;
    cout << "╠════════════════════════════════════════╣" << endl;
    cout << "║ 1. Создать новый граф                 ║" << endl;
    cout << "║ 2. Добавить ребро                     ║" << endl;
    cout << "║ 3. Удалить ребро                      ║" << endl;
    cout << "║ 4. Показать граф (перечень рёбер)     ║" << endl;
    cout << "║ 5. Показать граф (списки смежности)   ║" << endl;
    cout << "║ 6. Найти сильно связные компоненты    ║" << endl;
    cout << "║ 7. Построить матрицу достижимости     ║" << endl;
    cout << "║ 8. Загрузить тестовый граф (10 в.)    ║" << endl;
    cout << "║ 9. Сгенерировать случайный граф       ║" << endl;
    cout << "║ 0. Выход                              ║" << endl;
    cout << "╚════════════════════════════════════════╝" << endl;
    cout << "Выбор: ";
}

// ════════════════════════════════════════════════════════════
// ГЛАВНАЯ ФУНКЦИЯ
// ════════════════════════════════════════════════════════════

int main() {
    cout << "\n╔════════════════════════════════════════════════╗" << endl;
    cout << "║   ГРАФ НА ОСНОВЕ ПЕРЕЧНЯ РЁБЕР                ║" << endl;
    cout << "║   Сильно связные компоненты + Уоршалл        ║" << endl;
    cout << "╚════════════════════════════════════════════════╝" << endl;

    Graph* graph = nullptr;
    int choice;

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1: {
                int vertices;
                cout << "\nВведите количество вершин: ";
                cin >> vertices;

                if (vertices <= 0) {
                    cout << "⚠ Ошибка: должно быть > 0!" << endl;
                    break;
                }

                delete graph;
                graph = new Graph(vertices);
                graph->inputGraph();
                break;
            }

            case 2: {
                if (!graph) {
                    cout << "\n⚠ Сначала создайте граф!" << endl;
                    break;
                }

                int from, to;
                cout << "\nВведите ребро (откуда куда): ";
                cin >> from >> to;
                graph->addEdge(from - 1, to - 1);
                break;
            }

            case 3: {
                if (!graph) {
                    cout << "\n⚠ Сначала создайте граф!" << endl;
                    break;
                }

                int from, to;
                cout << "\nВведите ребро для удаления: ";
                cin >> from >> to;
                graph->removeEdge(from - 1, to - 1);
                break;
            }

            case 4: {
                if (!graph) {
                    cout << "\n⚠ Сначала создайте граф!" << endl;
                    break;
                }
                graph->displayEdgeList();
                break;
            }

            case 5: {
                if (!graph) {
                    cout << "\n⚠ Сначала создайте граф!" << endl;
                    break;
                }
                graph->displayAdjList();
                break;
            }

            case 6: {
                if (!graph) {
                    cout << "\n⚠ Сначала создайте граф!" << endl;
                    break;
                }

                auto scc = graph->findStronglyConnectedComponents();
                displaySCC(scc);
                break;
            }

            case 7: {
                if (!graph) {
                    cout << "\n⚠ Сначала создайте граф!" << endl;
                    break;
                }

                auto reach = graph->warshallReachabilityMatrix();
                displayReachabilityMatrix(reach);
                break;
            }

            case 8: {
                delete graph;
                graph = new Graph(10);
                loadTestGraph(*graph);
                graph->displayAdjList();
                break;
            }

            case 9: {
                int vertices, edges;
                cout << "\nВведите количество вершин: ";
                cin >> vertices;
                cout << "Введите количество рёбер: ";
                cin >> edges;

                char useSeed;
                int seed = -1;
                cout << "Использовать seed? (y/n): ";
                cin >> useSeed;

                if (useSeed == 'y' || useSeed == 'Y') {
                    cout << "Введите seed: ";
                    cin >> seed;
                }

                delete graph;
                graph = new Graph(vertices);
                graph->generateRandomGraph(edges, seed);
                break;
            }

            case 0: {
                cout << "\n╔════════════════════════════════════════╗" << endl;
                cout << "║   До свидания!                        ║" << endl;
                cout << "╚════════════════════════════════════════╝\n" << endl;
                break;
            }

            default: {
                cout << "\n⚠ Неверный выбор!" << endl;
                break;
            }
        }

    } while (choice != 0);

    delete graph;
    return 0;
}