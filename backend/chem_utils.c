#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "chem_utils.h"
#include "cJSON.h"

#define MAX_ELEM 50
#define MAX_COMP 20

/* Globals */
Element *elements = NULL;
int element_count = 0;

/* ---------- Utility functions ---------- */

/* strcasestr replacement for Windows */
char *strcasestr(const char *haystack, const char *needle) {
    if (!needle) return (char)haystack;
    for (; *haystack; haystack++) {
        if (tolower((unsigned char)*haystack) == tolower((unsigned char)*needle)) {
            const char *h = haystack+1;
            const char *n = needle+1;
            while (*n && *h && tolower((unsigned char)*h) == tolower((unsigned char)*n)) { h++; n++; }
            if (!n) return (char)haystack;
        }
    }
    return NULL;
}


long gcd_long(long a, long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    if (b == 0) return a;
    while (b) { long t = a % b; a = b; b = t; }
    return a;
}
long abs_long(long x){ return x < 0 ? -x : x; }

/* Fraction helpers */
Fraction make_frac(long n, long d) {
    if (d < 0) { n = -n; d = -d; }
    if (n == 0) { Fraction r = {0,1}; return r; }
    long g = gcd_long(abs_long(n), abs_long(d));
    Fraction r = { n / g, d / g };
    return r;
}
Fraction frac_add(Fraction a, Fraction b) {
    long n = a.num * b.den + b.num * a.den;
    long d = a.den * b.den;
    return make_frac(n,d);
}
Fraction frac_sub(Fraction a, Fraction b) {
    long n = a.num * b.den - b.num * a.den;
    long d = a.den * b.den;
    return make_frac(n,d);
}
Fraction frac_mul(Fraction a, Fraction b) {
    long n = a.num * b.num;
    long d = a.den * b.den;
    return make_frac(n,d);
}
Fraction frac_div(Fraction a, Fraction b) {
    long n = a.num * b.den;
    long d = a.den * b.num;
    return make_frac(n,d);
}
Fraction frac_neg(Fraction a) { return make_frac(-a.num, a.den); }

/* returns 1 if all element symbols in formula exist, 0 otherwise */
int validate_formula(const char *formula) {
    if (!formula) return 0;
    Compound c;
    parse_formula(formula, &c);
    if (c.elem_count == 0) return 0;
    for (int i = 0; i < c.elem_count; i++) {
        Element *e = get_element(c.elements[i].symbol);
        if (!e) return 0; // unknown element
    }
    return 1;
}

/* ---------- Load elements from JSON ---------- */

void load_elements(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) { perror("fopen elements.json"); exit(1); }

    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *data = malloc(len + 1);
    if (!data) { fclose(f); fprintf(stderr,"malloc failed\n"); exit(1); }
    fread(data, 1, len, f);
    data[len] = '\0';
    fclose(f);

    cJSON *json = cJSON_Parse(data);
    if (!json) { fprintf(stderr, "Error parsing JSON file.\n"); free(data); exit(1); }

    element_count = cJSON_GetArraySize(json);
    elements = malloc(sizeof(Element) * element_count);
    if (!elements) { fprintf(stderr,"malloc failed\n"); cJSON_Delete(json); free(data); exit(1); }

    for (int i = 0; i < element_count; i++) {
        cJSON *item = cJSON_GetArrayItem(json, i);
        if (!item) continue;
        cJSON *symbol = cJSON_GetObjectItem(item, "symbol");
        cJSON *name = cJSON_GetObjectItem(item, "name");
        cJSON *num = cJSON_GetObjectItem(item, "atomicNumber");
        cJSON *mass = cJSON_GetObjectItem(item, "massNumber");
        cJSON *group = cJSON_GetObjectItem(item, "group");
        cJSON *period = cJSON_GetObjectItem(item, "period");

        if (!symbol || !name || !num || !mass) continue;

        strncpy(elements[i].symbol, symbol->valuestring, sizeof(elements[i].symbol)-1);
        elements[i].symbol[sizeof(elements[i].symbol)-1] = '\0';
        strncpy(elements[i].name, name->valuestring, sizeof(elements[i].name)-1);
        elements[i].name[sizeof(elements[i].name)-1] = '\0';

        elements[i].atomic_number = num->valueint;
        elements[i].atomic_mass = (float)mass->valuedouble;

        elements[i].group = (group && group->type==cJSON_Number) ? group->valueint : -1;
        elements[i].period = (period && period->type==cJSON_Number) ? period->valueint : -1;
    }

    cJSON_Delete(json);
    free(data);
}

/* ---------- Mass computation ---------- */

typedef struct {
    float *data;
    int top;
    int capacity;
} MassStack;

MassStack* create_stack(int capacity) {
    MassStack *s = malloc(sizeof(MassStack));
    s->data = malloc(sizeof(float) * capacity);
    s->top = -1;
    s->capacity = capacity;
    return s;
}
void push(MassStack *s, float val) { s->data[++s->top] = val; }
float pop(MassStack *s) { return s->data[s->top--]; }
void free_stack(MassStack *s) { free(s->data); free(s); }

Element* get_element(const char *symbol) {
    for (int i = 0; i < element_count; i++)
        if (strcasecmp(elements[i].symbol, symbol) == 0)
            return &elements[i];
    return NULL;
}

void compute_mass(const char *formula) {
    MassStack *stack = create_stack(200);
    push(stack, 0);

    int i = 0;
    while (formula[i]) {
        if (isupper((unsigned char)formula[i])) {
            char sym[4] = { formula[i], '\0', '\0', '\0' };
            i++;
            if (islower((unsigned char)formula[i])) { sym[1] = formula[i]; i++; }
            int count = 0;
            while (isdigit((unsigned char)formula[i])) { count = count*10 + (formula[i]-'0'); i++; }
            if (count == 0) count = 1;

            Element *e = get_element(sym);
            if (!e) { printf("Unknown element: %s\n", sym); free_stack(stack); return; }
            stack->data[stack->top] += e->atomic_mass * count;

        } else if (formula[i]=='(' || formula[i]=='[') { push(stack,0); i++; }
        else if (formula[i]==')' || formula[i]==']') {
            i++;
            int count=0;
            while (isdigit((unsigned char)formula[i])) { count=count*10+(formula[i]-'0'); i++; }
            if (count==0) count=1;
            float group_mass = pop(stack);
            stack->data[stack->top] += group_mass*count;
        } else i++;
    }

    if (stack->top != 0) { printf("Error: mismatched parentheses or brackets\n"); free_stack(stack); return; }
    float total_mass = pop(stack);
    printf("Mass of %s: %.2f g/mol\n", formula, total_mass);
    free_stack(stack);
}

/* ---------- Formula parser ---------- */

void parse_formula(const char* formula, Compound* c) {
    c->elem_count = 0;
    int i=0;
    while(formula[i]) {
        if(isupper((unsigned char)formula[i])) {
            char sym[4] = {formula[i], '\0','\0','\0'}; i++;
            if(islower((unsigned char)formula[i])) { sym[1]=formula[i]; i++; }
            int count=0; while(isdigit((unsigned char)formula[i])) { count=count*10+(formula[i]-'0'); i++; }
            if(count==0) count=1;
            int found=0;
            for(int j=0;j<c->elem_count;j++) {
                if(strcmp(c->elements[j].symbol,sym)==0){ c->elements[j].count+=count; found=1; break;}
            }
            if(!found){ strncpy(c->elements[c->elem_count].symbol,sym,3); c->elements[c->elem_count].count=count; c->elem_count++; }
        } else if(formula[i]=='(' || formula[i]=='[') {
            int start=i+1, level=1; i++;
            while(formula[i] && level>0) { if(formula[i]=='('||formula[i]=='[') level++; else if(formula[i]==')'||formula[i]==']') level--; i++; }
            int end=i-1; char group[100]; int glen=end-start; if(glen<=0) continue;
            strncpy(group,formula+start,glen); group[glen]='\0';
            int mul=0; while(isdigit((unsigned char)formula[i])) { mul=mul*10+(formula[i]-'0'); i++; } if(mul==0) mul=1;
            Compound g; parse_formula(group,&g);
            for(int k=0;k<g.elem_count;k++){
                int found=0;
                for(int j=0;j<c->elem_count;j++){ if(strcmp(c->elements[j].symbol,g.elements[k].symbol)==0){ c->elements[j].count+=g.elements[k].count*mul; found=1; break; } }
                if(!found){ strncpy(c->elements[c->elem_count].symbol,g.elements[k].symbol,3); c->elements[c->elem_count].count=g.elements[k].count*mul; c->elem_count++; }
            }
        } else i++;
    }
}

/* ---------- Matrix solver & equation balancer ---------- */

void solve_matrix(int mat[MAX_ELEM][MAX_COMP], int rows, int cols, int *coeffs) {
    Fraction f[MAX_ELEM][MAX_COMP];
    for(int i=0;i<rows;i++) for(int j=0;j<cols;j++) f[i][j]=make_frac(mat[i][j],1);

    int r=0;
    for(int c=0;c<cols && r<rows;c++){
        int pivot=-1;
        for(int i=r;i<rows;i++){ if(f[i][c].num!=0){ pivot=i; break; } }
        if(pivot==-1) continue;
        if(pivot!=r){ for(int k=0;k<cols;k++){ Fraction t=f[r][k]; f[r][k]=f[pivot][k]; f[pivot][k]=t; } }
        for(int i=r+1;i<rows;i++){ if(f[i][c].num==0) continue; Fraction factor=frac_div(f[i][c],f[r][c]); for(int k=c;k<cols;k++) f[i][k]=frac_sub(f[i][k],frac_mul(f[r][k],factor)); }
        r++;
    }

    Fraction solution[MAX_COMP];
    for(int i=0;i<cols;i++) solution[i]=make_frac(0,1);
    solution[cols-1]=make_frac(1,1);

    for(int i=rows-1;i>=0;i--){
        int lead=-1;
        for(int j=0;j<cols;j++){ if(f[i][j].num!=0){ lead=j; break; } }
        if(lead==-1) continue;
        Fraction sum=make_frac(0,1);
        for(int j=lead+1;j<cols;j++) sum=frac_add(sum,frac_mul(f[i][j],solution[j]));
        if(f[i][lead].num==0) continue;
        solution[lead]=frac_neg(frac_div(sum,f[i][lead]));
    }

    long den_arr[MAX_COMP];
    for(int i=0;i<cols;i++) den_arr[i]=solution[i].den;
    long lcm=den_arr[0]?den_arr[0]:1;
    for(int i=1;i<cols;i++){ if(den_arr[i]==0) den_arr[i]=1; long g=gcd_long(lcm,den_arr[i]); lcm=(lcm/g)*den_arr[i]; }
    if(lcm==0) lcm=1;

    for(int i=0;i<cols;i++){ long val=solution[i].num*(lcm/solution[i].den); coeffs[i]=(int)val; }

    for(int i=0;i<cols;i++){ if(coeffs[i]!=0){ if(coeffs[i]<0){ for(int j=0;j<cols;j++) coeffs[j]=-coeffs[j]; } break; } }

    long g=0;
    for(int i=0;i<cols;i++){ if(coeffs[i]!=0){ if(g==0) g=abs_long(coeffs[i]); else g=gcd_long(g,abs_long(coeffs[i])); } }
    if(g==0) g=1;
    for(int i=0;i<cols;i++) coeffs[i]/=g;
}

/* ---------- Helpers for trimming ---------- */
char *trim_inplace(char *s) {
    if(!s) return s;
    while(isspace((unsigned char)*s)) s++;
    char *end=s+strlen(s)-1;
    while(end>s && isspace((unsigned char)*end)) {*end='\0'; end--;}
    return s;
}

/* ---------- Balance equation ---------- */
void balance_equation(const char* reactants_str, const char* products_str) {
    char *rdup=strdup(reactants_str), *pdup=strdup(products_str);
    if(!rdup||!pdup){ fprintf(stderr,"strdup failed\n"); return; }

    char *reactants[20], *products[20]; int reactant_count=0, product_count=0;
    char *tok=strtok(rdup,"+"); while(tok){ reactants[reactant_count++]=trim_inplace(tok); tok=strtok(NULL,"+"); }
    tok=strtok(pdup,"+"); while(tok){ products[product_count++]=trim_inplace(tok); tok=strtok(NULL,"+"); }

    int total=0; Compound compounds[40];
    for(int i=0;i<reactant_count;i++){ strncpy(compounds[total].formula,reactants[i],sizeof(compounds[total].formula)-1); compounds[total].formula[sizeof(compounds[total].formula)-1]='\0'; parse_formula(reactants[i],&compounds[total]); total++; }
    for(int i=0;i<product_count;i++){ strncpy(compounds[total].formula,products[i],sizeof(compounds[total].formula)-1); compounds[total].formula[sizeof(compounds[total].formula)-1]='\0'; parse_formula(products[i],&compounds[total]); total++; }

    char elem_list[100][4]; int elem_count=0;
    for(int i=0;i<total;i++){ for(int j=0;j<compounds[i].elem_count;j++){
        int found=0; for(int k=0;k<elem_count;k++) if(strcasecmp(elem_list[k],compounds[i].elements[j].symbol)==0){found=1;break;}
        if(!found){ strncpy(elem_list[elem_count],compounds[i].elements[j].symbol,3); elem_list[elem_count][3]='\0'; elem_count++; }
    }}

    if(elem_count==0){ printf("No elements found in equation.\n"); free(rdup); free(pdup); return; }

    int mat[MAX_ELEM][MAX_COMP]; memset(mat,0,sizeof(mat));
    for(int i=0;i<elem_count;i++){ for(int j=0;j<total;j++){ int c=0; for(int k=0;k<compounds[j].elem_count;k++) if(strcasecmp(compounds[j].elements[k].symbol,elem_list[i])==0){c=compounds[j].elements[k].count; break;} if(j<reactant_count) mat[i][j]=c; else mat[i][j]=-c; }}

    int coeffs[MAX_COMP]={0}; solve_matrix(mat,elem_count,total,coeffs);

    printf("Balanced equation: ");
    for(int i=0;i<reactant_count;i++){ if(i>0) printf(" + "); int c=coeffs[i]; if(c==1) printf("%s",trim_inplace(reactants[i])); else printf("%d%s",c,trim_inplace(reactants[i])); }
    printf(" -> ");
    for(int i=0;i<product_count;i++){ if(i>0) printf(" + "); int c=coeffs[i+reactant_count]; if(c==1) printf("%s",trim_inplace(products[i])); else printf("%d%s",c,trim_inplace(products[i])); }
    printf("\n");

    free(rdup); free(pdup);
}

/* ---------- Find element ---------- */
/* ---------- Find element ---------- */
void find_element(const char* query) {
    if (!query || strlen(query) == 0) {
        printf("No query provided.\n");
        return;
    }

    char qcopy[128];
    strncpy(qcopy, query, sizeof(qcopy)-1);
    qcopy[sizeof(qcopy)-1] = '\0';
    char *q = trim_inplace(qcopy);

    // First, try exact symbol match (length <= 2)
    if (strlen(q) <= 2) {
        for (int i = 0; i < element_count; i++) {
            if (strcasecmp(elements[i].symbol, q) == 0) {
                printf("Element: %s (%s), Z=%d, Mass=%.2f, Group=%d, Period=%d\n",
                    elements[i].name,
                    elements[i].symbol,
                    elements[i].atomic_number,
                    elements[i].atomic_mass,
                    elements[i].group,
                    elements[i].period
                );
                return; // stop after first exact match
            }
        }
    }

    // Next, check for name substring match (case-insensitive)
    int found = 0;
    for (int i = 0; i < element_count; i++) {
        if (strcasestr(elements[i].name, q)) {
            printf("Element: %s (%s), Z=%d, Mass=%.2f, Group=%d, Period=%d\n",
                elements[i].name,
                elements[i].symbol,
                elements[i].atomic_number,
                elements[i].atomic_mass,
                elements[i].group,
                elements[i].period
            );
            found = 1;
        }
    }

    if (!found) {
        printf("No elements matching '%s' found.\n", q);
    }
}