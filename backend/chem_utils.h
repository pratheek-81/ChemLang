#ifndef CHEM_UTILS_H
#define CHEM_UTILS_H

#define MAX_ELEM 50
#define MAX_COMP 20

typedef struct {
    char symbol[4];
    char name[32];
    int atomic_number;
    float atomic_mass;
    int group;
    int period;
} Element;

typedef struct {
    char symbol[4];
    int count;
} ElemCount;

typedef struct {
    char formula[128];
    ElemCount elements[MAX_ELEM];
    int elem_count;
} Compound;

typedef struct {
    long num;
    long den;
} Fraction;

/* Function declarations */
void load_elements(const char *filename);
Element* get_element(const char *symbol);
int validate_formula(const char *formula);
void parse_formula(const char* formula, Compound* c);
void compute_mass(const char* formula);
void balance_equation(const char* reactants_str, const char* products_str);
void find_element(const char* query);

#endif