#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>

int safeInputInt(const char* prompt, int min, int max) {
    int value;
    char buffer[100];
    int success = 0;

    while (!success) {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Ошибка ввода!\n");
            continue;
        }

        char* endptr;
        value = strtol(buffer, &endptr, 10);

        if (*endptr != '\n' && *endptr != '\0') {
            while (*endptr != '\0' && isspace(*endptr)) {
                endptr++;
            }
            if (*endptr != '\0') {
                printf("Ошибка: введите целое число!\n");
                continue;
            }
        }

        if (value < min || value > max) {
            printf("Ошибка: число должно быть в диапазоне от %d до %d!\n", min, max);
            continue;
        }

        success = 1;
    }

    return value;
}

double safeInputDouble(const char* prompt, double min, double max) {
    double value;
    char buffer[100];
    int success = 0;

    while (!success) {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Ошибка ввода!\n");
            continue;
        }

        char* endptr;
        value = strtod(buffer, &endptr);

        if (*endptr != '\n' && *endptr != '\0') {
            while (*endptr != '\0' && isspace(*endptr)) {
                endptr++;
            }
            if (*endptr != '\0') {
                printf("Ошибка: введите число!\n");
                continue;
            }
        }

        if (value < min || value > max) {
            printf("Ошибка: число должно быть в диапазоне от %.1f до %.1f!\n", min, max);
            continue;
        }

        success = 1;
    }

    return value;
}

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

int** createMatrix(int n) {
    int** matrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        matrix[i] = (int*)calloc(n, sizeof(int));
    }
    return matrix;
}

void freeMatrix(int** matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

void printMatrix(int** matrix, int n, const char* name) {
    printf("%s (%dx%d):\n", name, n, n);
    printf("   ");
    for (int j = 0; j < n; j++) {
        printf("%2d ", j);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%2d ", i);
        for (int j = 0; j < n; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

Node** createAdjacencyList(int n) {
    Node** list = (Node**)malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++) {
        list[i] = NULL;
    }
    return list;
}

void addEdgeToList(Node** list, int src, int dest) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = dest;
    newNode->next = list[src];
    list[src] = newNode;
}

void printAdjacencyList(Node** list, int n, const char* name) {
    printf("%s:\n", name);
    for (int i = 0; i < n; i++) {
        printf("Вершина %d: ", i);
        Node* current = list[i];

        int has_self_loop = 0;
        Node* check_loop = list[i];
        while (check_loop != NULL) {
            if (check_loop->vertex == i) {
                has_self_loop = 1;
                break;
            }
            check_loop = check_loop->next;
        }

        if (has_self_loop) {
            printf("(%d) ", i);
        }

        while (current != NULL) {
            if (current->vertex != i) {
                printf("%d ", current->vertex);
            }
            current = current->next;
        }
        printf("\n");
    }
    printf("\n");
}

void freeAdjacencyList(Node** list, int n) {
    for (int i = 0; i < n; i++) {
        Node* current = list[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(list);
}

int** generateRandomGraph(int n, double p) {
    int** matrix = createMatrix(n);

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            if (i == j) {
                if ((double)rand() / RAND_MAX < p / 3) {
                    matrix[i][j] = 1;
                }
            }
            else {
                if ((double)rand() / RAND_MAX < p) {
                    matrix[i][j] = matrix[j][i] = 1;
                }
            }
        }
    }
    return matrix;
}

Node** matrixToList(int** matrix, int n) {
    Node** list = createAdjacencyList(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 1) {
                addEdgeToList(list, i, j);
            }
        }
    }
    return list;
}

int** identifyVertices(int** matrix, int n, int v1, int v2) {
    if (v1 == v2 || v1 >= n || v2 >= n) return matrix;

    int new_n = n - 1;
    int** new_matrix = createMatrix(new_n);

    for (int i = 0; i < n; i++) {
        if (i == v2) continue;

        int new_i = (i > v2) ? i - 1 : i;
        if (i == v1) new_i = v1;

        for (int j = 0; j < n; j++) {
            if (j == v2) continue;

            int new_j = (j > v2) ? j - 1 : j;
            if (j == v1) new_j = v1;

            int value = matrix[i][j];

            if (new_i == v1 && new_j == v1) {
                value = 0;
            }
            else if (i == v1 || i == v2) {
                value = matrix[v1][j] || matrix[v2][j];
            }
            else if (j == v1 || j == v2) {
                value = matrix[i][v1] || matrix[i][v2];
            }

            new_matrix[new_i][new_j] = value;
        }
    }

    return new_matrix;
}

int** contractEdge(int** matrix, int n, int v1, int v2) {
    if (v1 == v2 || v1 >= n || v2 >= n || matrix[v1][v2] == 0) {
        printf("Ошибка: ребро между вершинами %d и %d не существует!\n", v1, v2);
        return matrix;
    }

    int** temp_matrix = createMatrix(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            temp_matrix[i][j] = matrix[i][j];
        }
    }
    temp_matrix[v1][v2] = 0;
    temp_matrix[v2][v1] = 0;

    int** result = identifyVertices(temp_matrix, n, v1, v2);

    freeMatrix(temp_matrix, n);
    return result;
}

int** splitVertex(int** matrix, int n, int v) {
    if (v >= n) return matrix;

    int new_n = n + 1;
    int** new_matrix = createMatrix(new_n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            new_matrix[i][j] = matrix[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        if (matrix[v][i] == 1) {
            new_matrix[new_n - 1][i] = 1;
            new_matrix[i][new_n - 1] = 1;
        }
    }

    new_matrix[v][new_n - 1] = 1;
    new_matrix[new_n - 1][v] = 1;

    return new_matrix;
}

Node** identifyVerticesList(Node** list, int n, int v1, int v2) {
    if (v1 == v2 || v1 >= n || v2 >= n) return list;

    int new_n = n - 1;
    Node** new_list = createAdjacencyList(new_n);

    int* combined_edges = (int*)calloc(n, sizeof(int));

    Node* current = list[v1];
    while (current != NULL) {
        int dest = current->vertex;
        if (dest != v2) {
            combined_edges[dest] = 1;
        }
        current = current->next;
    }

    current = list[v2];
    while (current != NULL) {
        int dest = current->vertex;
        if (dest != v1) {
            if (dest == v2) dest = v1;
            combined_edges[dest] = 1;
        }
        current = current->next;
    }

    for (int i = 0; i < n; i++) {
        if (i == v2) continue;

        int new_i = (i > v2) ? i - 1 : i;
        if (i == v1) new_i = v1;

        if (i == v1) {
            for (int j = 0; j < n; j++) {
                if (combined_edges[j] && j != new_i) {
                    int new_j = (j > v2) ? j - 1 : j;
                    if (j == v1) new_j = v1;
                    int exists = 0;
                    Node* check = new_list[new_i];
                    while (check != NULL) {
                        if (check->vertex == new_j) {
                            exists = 1;
                            break;
                        }
                        check = check->next;
                    }
                    if (!exists) {
                        addEdgeToList(new_list, new_i, new_j);
                    }
                }
            }
        }
        else {
            int* added_edges = (int*)calloc(new_n, sizeof(int));

            current = list[i];
            while (current != NULL) {
                int dest = current->vertex;
                int new_dest = (dest > v2) ? dest - 1 : dest;
                if (dest == v2) new_dest = v1;
                if (dest == v1) new_dest = v1;

                if (!added_edges[new_dest] && new_i != new_dest) {
                    addEdgeToList(new_list, new_i, new_dest);
                    added_edges[new_dest] = 1;
                }
                current = current->next;
            }
            free(added_edges);
        }
    }

    free(combined_edges);
    return new_list;
}

Node** contractEdgeList(Node** list, int n, int v1, int v2) {
    int edge_exists = 0;
    Node* current = list[v1];
    while (current != NULL) {
        if (current->vertex == v2) {
            edge_exists = 1;
            break;
        }
        current = current->next;
    }

    if (!edge_exists) {
        current = list[v2];
        while (current != NULL) {
            if (current->vertex == v1) {
                edge_exists = 1;
                break;
            }
            current = current->next;
        }
    }

    if (!edge_exists) {
        printf("Ошибка: ребро между вершинами %d и %d не существует!\n", v1, v2);
        return list;
    }

    Node** temp_list = createAdjacencyList(n);

    for (int i = 0; i < n; i++) {
        current = list[i];
        while (current != NULL) {
            int dest = current->vertex;
            if (!((i == v1 && dest == v2) || (i == v2 && dest == v1))) {
                addEdgeToList(temp_list, i, dest);
            }
            current = current->next;
        }
    }

    Node** result = identifyVerticesList(temp_list, n, v1, v2);

    freeAdjacencyList(temp_list, n);

    return result;
}

Node** splitVertexList(Node** list, int n, int v) {
    if (v >= n) return list;

    int new_n = n + 1;
    Node** new_list = createAdjacencyList(new_n);

    for (int i = 0; i < n; i++) {
        Node* current = list[i];
        int* added_edges = (int*)calloc(new_n, sizeof(int));

        while (current != NULL) {
            int dest = current->vertex;
            if (!added_edges[dest]) {
                addEdgeToList(new_list, i, dest);
                added_edges[dest] = 1;
            }
            current = current->next;
        }
        free(added_edges);
    }

    Node* current = list[v];
    int* added_edges = (int*)calloc(new_n, sizeof(int));

    while (current != NULL) {
        int dest = current->vertex;
        if (!added_edges[dest]) {
            addEdgeToList(new_list, new_n - 1, dest);
            added_edges[dest] = 1;
        }
        current = current->next;
    }
    free(added_edges);

    int exists1 = 0, exists2 = 0;
    current = new_list[v];
    while (current != NULL) {
        if (current->vertex == new_n - 1) {
            exists1 = 1;
            break;
        }
        current = current->next;
    }

    current = new_list[new_n - 1];
    while (current != NULL) {
        if (current->vertex == v) {
            exists2 = 1;
            break;
        }
        current = current->next;
    }

    if (!exists1) {
        addEdgeToList(new_list, v, new_n - 1);
    }
    if (!exists2) {
        addEdgeToList(new_list, new_n - 1, v);
    }

    return new_list;
}

int** unionGraphs(int** m1, int n1, int** m2, int n2) {
    int n = (n1 > n2) ? n1 : n2;
    int** result = createMatrix(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val1 = (i < n1&& j < n1) ? m1[i][j] : 0;
            int val2 = (i < n2&& j < n2) ? m2[i][j] : 0;
            result[i][j] = val1 || val2;
        }
    }
    return result;
}

int** intersectGraphs(int** m1, int n1, int** m2, int n2) {
    int n = (n1 < n2) ? n1 : n2;
    int** result = createMatrix(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i][j] = m1[i][j] && m2[i][j];
        }
    }
    return result;
}

int** ringSumGraphs(int** m1, int n1, int** m2, int n2) {
    int n = (n1 > n2) ? n1 : n2;
    int** result = createMatrix(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val1 = (i < n1&& j < n1) ? m1[i][j] : 0;
            int val2 = (i < n2&& j < n2) ? m2[i][j] : 0;
            result[i][j] = val1 != val2;
        }
    }
    return result;
}

int** cartesianProduct(int** m1, int n1, int** m2, int n2) {
    int new_n = n1 * n2;
    int** result = createMatrix(new_n);

    for (int i1 = 0; i1 < n1; i1++) {
        for (int i2 = 0; i2 < n2; i2++) {
            for (int j1 = 0; j1 < n1; j1++) {
                for (int j2 = 0; j2 < n2; j2++) {
                    int idx1 = i1 * n2 + i2;
                    int idx2 = j1 * n2 + j2;

                    if ((i1 == j1 && m2[i2][j2] == 1) ||
                        (i2 == j2 && m1[i1][j1] == 1)) {
                        result[idx1][idx2] = 1;
                    }
                }
            }
        }
    }

    return result;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    printf("=== ГЕНЕРАЦИЯ ГРАФОВ ===\n");

    int n1 = safeInputInt("Введите размер графа G1 (2-10): ", 2, 10);
    double p1 = safeInputDouble("Введите вероятность ребра для G1 (0.1-0.9): ", 0.1, 0.9);

    int n2 = safeInputInt("Введите размер графа G2 (2-10): ", 2, 10);
    double p2 = safeInputDouble("Введите вероятность ребра для G2 (0.1-0.9): ", 0.1, 0.9);

    printf("\n=== ЗАДАНИЕ 1 ===\n\n");

    int** M1 = generateRandomGraph(n1, p1);
    int** M2 = generateRandomGraph(n2, p2);

    printMatrix(M1, n1, "Матрица смежности G1 (M1)");
    printMatrix(M2, n2, "Матрица смежности G2 (M2)");

    Node** L1 = matrixToList(M1, n1);
    Node** L2 = matrixToList(M2, n2);

    printAdjacencyList(L1, n1, "Список смежности G1 (L1)");
    printAdjacencyList(L2, n2, "Список смежности G2 (L2)");

    printf("=== ЗАДАНИЕ 2 ===\n\n");

    printf("ОПЕРАЦИИ НАД МАТРИЦЕЙ G1:\n");

    int v1 = safeInputInt("Введите первую вершину для отождествления (0 до %d): ", 0, n1 - 1);
    int v2 = safeInputInt("Введите вторую вершину для отождествления (0 до %d): ", 0, n1 - 1);

    if (v1 == v2) {
        printf("Ошибка: вершины должны быть разными!\n");
    }
    else {
        int** identified = identifyVertices(M1, n1, v1, v2);
        printMatrix(identified, n1 - 1, "G1 после отождествления вершин");
        freeMatrix(identified, n1 - 1);
    }

    printf("\n");
    v1 = safeInputInt("Введите первую вершину ребра для стягивания (0 до %d): ", 0, n1 - 1);
    v2 = safeInputInt("Введите вторую вершину ребра для стягивания (0 до %d): ", 0, n1 - 1);

    if (v1 == v2) {
        printf("Ошибка: вершины должны быть разными!\n");
    }
    else {
        int** contracted = contractEdge(M1, n1, v1, v2);
        if (contracted != M1) {
            printMatrix(contracted, n1 - 1, "G1 после стягивания ребра");
            freeMatrix(contracted, n1 - 1);
        }
    }

    printf("\n");
    int v = safeInputInt("Введите вершину для расщепления (0 до %d): ", 0, n1 - 1);
    int** splitted = splitVertex(M1, n1, v);
    printMatrix(splitted, n1 + 1, "G1 после расщепления вершины");
    freeMatrix(splitted, n1 + 1);

    printf("\nОПЕРАЦИИ НАД СПИСКОМ СМЕЖНОСТИ G1:\n");

    v1 = safeInputInt("Введите первую вершину для отождествления (0 до %d): ", 0, n1 - 1);
    v2 = safeInputInt("Введите вторую вершину для отождествления (0 до %d): ", 0, n1 - 1);

    if (v1 == v2) {
        printf("Ошибка: вершины должны быть разными!\n");
    }
    else {
        Node** identified_list = identifyVerticesList(L1, n1, v1, v2);
        printAdjacencyList(identified_list, n1 - 1, "G1 после отождествления вершин (список)");
        freeAdjacencyList(identified_list, n1 - 1);
    }

    printf("\n");
    v1 = safeInputInt("Введите первую вершину ребра для стягивания (0 до %d): ", 0, n1 - 1);
    v2 = safeInputInt("Введите вторую вершину ребра для стягивания (0 до %d): ", 0, n1 - 1);

    if (v1 == v2) {
        printf("Ошибка: вершины должны быть разными!\n");
    }
    else {
        Node** contracted_list = contractEdgeList(L1, n1, v1, v2);
        if (contracted_list != L1) {
            printAdjacencyList(contracted_list, n1 - 1, "G1 после стягивания ребра (список)");
            freeAdjacencyList(contracted_list, n1 - 1);
        }
    }

    printf("\n");
    v = safeInputInt("Введите вершину для расщепления (0 до %d): ", 0, n1 - 1);
    Node** splitted_list = splitVertexList(L1, n1, v);
    printAdjacencyList(splitted_list, n1 + 1, "G1 после расщепления вершины (список)");
    freeAdjacencyList(splitted_list, n1 + 1);

    printf("=== ЗАДАНИЕ 3 ===\n\n");

    printf("БИНАРНЫЕ ОПЕРАЦИИ НАД МАТРИЦАМИ G1 И G2:\n");

    int** union_g = unionGraphs(M1, n1, M2, n2);
    int union_n = (n1 > n2) ? n1 : n2;
    printMatrix(union_g, union_n, "Объединение G1 U G2");
    freeMatrix(union_g, union_n);

    int** intersect_g = intersectGraphs(M1, n1, M2, n2);
    int intersect_n = (n1 < n2) ? n1 : n2;
    printMatrix(intersect_g, intersect_n, "Пересечение G1 n G2");
    freeMatrix(intersect_g, intersect_n);

    int** ring_sum_g = ringSumGraphs(M1, n1, M2, n2);
    int ring_sum_n = (n1 > n2) ? n1 : n2;
    printMatrix(ring_sum_g, ring_sum_n, "Кольцевая сумма G1 * G2");
    freeMatrix(ring_sum_g, ring_sum_n);

    printf("=== ЗАДАНИЕ 4 ===\n\n");

    printf("ДЕКАРТОВО ПРОИЗВЕДЕНИЕ G1 И G2:\n");

    int** cartesian = cartesianProduct(M1, n1, M2, n2);
    printMatrix(cartesian, n1 * n2, "Декартово произведение G1 x G2");

    freeMatrix(M1, n1);
    freeMatrix(M2, n2);
    freeMatrix(cartesian, n1 * n2);

    freeAdjacencyList(L1, n1);
    freeAdjacencyList(L2, n2);

    printf("Программа завершена. Нажмите Enter для выхода...");
    getchar();

    return 0;
}