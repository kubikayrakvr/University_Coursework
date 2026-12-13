#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define STR_LEN 500

#ifndef M_E
#define M_E 2.7182
#endif

#ifndef M_PI
#define M_PI 3.1415
#endif

// 1.	Bisection Yöntemi
// 2.	Regula-Falsi Yöntemi 
// 3.	Newton-Raphson Yöntemi
// 4.	NxN’lik bir matrisin tersi (N dinamik bir değer olmalıdır, 3-4 gibi küçük sayılar değil)
// 5.	Cholesky (ALU ) Yöntemi 
// 6.	Gauss Seidal Yöntemi
// 7.	Sayısal Türev (merkezi, ileri ve geri farklar tümü hesaplanmalıdır)
// 8.	Simpson Yöntemi(hem 1/3, hem de 3/8 hesaplamalı)
// 9.	Trapez Yöntemi
// 10.	Değişken dönüşümsüz Gregory Newton Enterpolasyonu

typedef struct Function Function;

typedef enum{
    SIN,
    COS,
    TAN,
    COT
} TRIGO_TYPE;

typedef enum{
    IS_CONSTANT,
    IS_TRIGO,
    IS_INV,
    IS_LOG,
    IS_LN,
    IS_EXP,
    IS_POLY,
    IS_GROUP
} TYPE;

typedef struct{
    TYPE type;
    TRIGO_TYPE trigo_type; 
    Function* base;
    Function* exponent;
    double coefficient;
    double value;
    char operator;
} Element;

struct Function{
    Element** elements;
    int element_count;
};

// Main Screen (Self Explanatory)
void MainScreen();

// Method Functions
void Bisection();
void Regula_Falsi();
void Newton_Raphson();
void InverseMatrix();
void Cholesky();
void Gauss_Seidel();
void NumericalDerivative();
void Simpson();
void Trapes();
void Gregory_Newton();

// Memory Handler Functions
void freeMatrix(double** matrix, int N);
void freeFunction(Function*);
void freeElement(Element*);

// Input Functions
double* getArray(int);
double** getMatricisedEquation(int);
double** getMatrix();
Function* getFunction();

// Extraction Functions
Function* extractFunction(char*);
void extractElement(char*, Element*);

// Creation Functions
double** createEmptyMatrix(int, int);
Function* createEmptyFunction();
Element* createEmptyElement();

// Function Structure Handling Functions
void addNewFunctionElement(Function*, Element*);
void detectElementType(char*, Element*);
void handleNewElement(char*, Function*, char);

// Solver Functions
double solveFunction(Function*, double);
double solveElement(Element*, double);

// Helper Functions
void printMatrix(double**, int, int);
char* customCopyStr(char*, int, int);
double stringToDouble(char*);
char* doubleToString(double);
int findParanthesesPair(char*, int);

// Method Helper Functions
void diagonalDominance(double** matrix, int N);
void swapRows(double** matrix, int row1, int row2, int N);
double fivePointDerivative(Function* function, double x);
double numericalBackwardDerivative(Function* function, double x, double h);
double numericalCentralDerivative(Function* function, double x, double h);
double numericalForwardDerivative(Function* function,double x, double h);
void generateInterpolationString(char* equation_string, double** difference_table, int interpolation_degree, double x0, double h, int n);

// There are equilevants to these in the math.h library we are utilizing but I thought we couldnt use them at first so I wrote my own versions 
// Mathematical Functions
double factorial(double x);
double ln(double x);
double log_base(double x, double base);
double poly(double coefficient, double x, double exponent);
double cot(double x);
double acot(double x);


int main(int argc, char* argv[]){
    MainScreen();
    return 0;
}

void MainScreen(){
    int ch;
    int choice = -1;
    char* input_function = NULL;
    double solved_function;

    while(choice != 0){
        printf("\n 0.  Quit\n");
        printf(" 1.  Bisection Method\n");
        printf(" 2.  Regula-Falsi Method\n");
        printf(" 3.  Newton-Raphson Method\n");
        printf(" 4.  Inverse Of A NxN Type Matrix\n");
        printf(" 5.  Cholesky (ALU) Method\n");
        printf(" 6.  Gauss Seidel Method\n");
        printf(" 7.  Numerical Derivatives\n");
        printf(" 8.  Simpson Method\n");
        printf(" 9.  Trapes Method\n");
        printf(" 10. Backwards Conversionless Gregory Newton Enterpolation\n");

        printf("\nEnter the method number to execute: ");
        scanf("%d", &choice);
        switch(choice){
            case 0:
            break;

            case 1:
                Bisection();
            break;

            case 2:
                Regula_Falsi();
            break;

            case 3:
                Newton_Raphson();
            break;

            case 4:
                InverseMatrix();
            break;

            case 5:
                Cholesky();
            break;

            case 6:
                Gauss_Seidel();
            break;

            case 7:
                NumericalDerivative();
            break;

            case 8:
                Simpson();
            break;

            case 9:
                Trapes();
            break;

            case 10:
                Gregory_Newton();
            break;

            default:
            printf("Invalid input, try again.\n");
        }
    }
    printf("\nProgram has been quit, have a nice day :)");
}





void Bisection(){
    double start, end, current, epsilon;
    double start_value, end_value, current_value;
    int stopping_condition;
    int max_iterations;
    int i;
    char found_root = 0;
    Function* function = getFunction();
    printf("Start value:\n");
    scanf("%lf", &start);
    printf("End value:\n");
    scanf("%lf", &end);
    printf("Epsilon value:\n");
    scanf("%lf", &epsilon);
    printf("1 = f(x) <= epsilon\n2 = (end - start) / 2^n <= epsilon\nStopping condition:\n");
    scanf("%d", &stopping_condition);
    printf("Max Iterations:\n");
    scanf("%d", &max_iterations);
    
    start_value = solveFunction(function, start);
    end_value = solveFunction(function, end);

    if((start_value * end_value) < 0){
        // Seperating this into 
        if(stopping_condition == 1){
            i = 0;
            do{
                printf("\nIteration %d:\n", i);
                printf("Start = %lf\n", start);
                printf("End = %lf\n", end);
                printf("Start Value = %lf\n", start_value);
                printf("End Value = %lf\n", end_value);

                current = (end + start) / 2.0;
                current_value = solveFunction(function, current);
                if((current_value * start_value) < 0){
                    end_value = current_value;
                    end = current;
                }
                else if((current_value * start_value) > 0){
                    start_value = current_value;
                    start = current;
                }
                else found_root = 1;
                i++;
            }while(!found_root && fabs(current_value) > epsilon && i < max_iterations);

            if(!found_root) printf("\nApproximate root: %lf\n", current);
            else{
                if(start_value == 0) printf("\n%lf is the root.\n", start);
                else printf("\n%lf is the root.\n\n", end);
            }
        }

        else if(stopping_condition == 2){
            i = 0;
            current = (end + start) / 2.0;
            while(!found_root && fabs(end - start) > epsilon && i < max_iterations){
                printf("\nIteration %d:\n", i);
                printf("Start = %lf\n", start);
                printf("End = %lf\n", end);
                printf("Start Value = %lf\n", start_value);
                printf("End Value = %lf\n", end_value);

                current = (end + start) / 2.0;
                current_value = solveFunction(function, current);

                if((current_value * start_value) < 0){
                    end_value = current_value;
                    end = current;
                }
                else if((current_value * start_value) > 0){
                    start_value = current_value;
                    start = current;
                }
                else found_root = 1;
                i++;
            }
            if(!found_root) printf("\nApproximate root: %lf\n", current);
            else{
                if(start_value == 0) printf("\n%lf is the root.\n", start);
                else printf("\n%lf is the root.\n", end);
            }
        }
        else printf("Invalid stopping condition.\n");
    }

    else if((start_value * end_value) == 0){
        if(start_value == 0) printf("\n%lf is the root.\n", start);
        else printf("\n%lf is the root.\n", end);
    }

    else{
        printf("Invalid start and end point, the function values of the start and end need to be different signs.\n");
    }
    freeFunction(function);
}





void Regula_Falsi(){
    double start, end, current, epsilon;
    double start_value, end_value, current_value;
    int stopping_condition;
    int max_iterations;
    char found_root = 0;
    int i;
    Function* function = getFunction();
    printf("Start value:\n");
    scanf("%lf", &start);
    printf("End value:\n");
    scanf("%lf", &end);
    printf("Epsilon value:\n");
    scanf("%lf", &epsilon);
    printf("1 = f(x) <= epsilon\n2 = (end - start) / 2^n <= epsilon\nStopping condition:\n");
    scanf("%d", &stopping_condition);
    printf("Max Iterations:\n");
    scanf("%d", &max_iterations);
    
    start_value = solveFunction(function, start);
    end_value = solveFunction(function, end);
    if((start_value * end_value) < 0){

        if(stopping_condition == 1){
            i = 0;
            do{
                printf("\nIteration %d:\n", i);
                printf("Start = %lf\n", start);
                printf("End = %lf\n", end);
                printf("Start Value = %lf\n", start_value);
                printf("End Value = %lf\n", end_value);

                current = (start * end_value - end * start_value) / (end_value - start_value);
                current_value = solveFunction(function, current);
                if((current_value * start_value) < 0){
                    end_value = current_value;
                    end = current;
                }
                else if((current_value * start_value) > 0){
                    start_value = current_value;
                    start = current;
                }
                else found_root = 1;

                i++;

            }while(!found_root && fabs(current_value) > epsilon && i < max_iterations);

            if(!found_root) printf("\nApproximate root: %lf\n", current);
            else{
                if(start_value == 0) printf("\n%lf is the root.\n", start);
                else printf("\n%lf is the root.\n", end);
            }
        }

        else if(stopping_condition == 2){
            i = 0;
            current = (start * end_value - end * start_value) / (end_value - start_value);
            while(!found_root && fabs(end - start) > epsilon && i < max_iterations){

                printf("\nIteration %d:\n", i);
                printf("Start = %lf\n", start);
                printf("End = %lf\n", end);
                printf("Start Value = %lf\n", start_value);
                printf("End Value = %lf\n", end_value);

                current = (start * end_value - end * start_value) / (end_value - start_value);
                current_value = solveFunction(function, current);

                if((current_value * start_value) < 0){
                    end_value = current_value;
                    end = current;
                }
                else if((current_value * start_value) > 0){
                    start_value = current_value;
                    start = current;
                }
                else{
                    if(start_value == 0) printf("\n%lf is the root.\n", start);
                    else printf("\n%lf is the root.\n", end);
                    found_root = 1;
                }
                i++;
            }

            if(!found_root) printf("\nApproximate root: %lf\n", current);
            else{
                if(start_value == 0) printf("\n%lf is the root.\n", start);
                else printf("\n%lf is the root.\n", end);
            }
        }

        else printf("Invalid stopping condition.\n");
    }

    else if((start_value * end_value) == 0){
        if(start_value == 0) printf("\n%lf is the root.\n", start);
        else printf("\n%lf is the root.\n", end);
    }

    else{
        printf("Invalid start and end point, the function values of the start and end need to be different signs.\n");
    }
    freeFunction(function);
}





void Newton_Raphson(){
    double current, previous, epsilon;
    double current_value;
    int stopping_condition;
    int max_iterations;
    int i;
    char found_root = 0;
    Function* function = getFunction();
    printf("x0:\n");
    scanf("%lf", &current);
    printf("Epsilon value:\n");
    scanf("%lf", &epsilon);
    printf("Max Iterations:\n");
    scanf("%d", &max_iterations);
    i = 0;
    do{
        printf("\nIteration %d:\n", i);

        current_value = solveFunction(function, current);
        if(current_value != 0){
            previous = current;
            current -= current_value / fivePointDerivative(function, current);
        }
        else found_root = 1;

        printf("Current = %lf\n", current);
        printf("Current Value = %lf\n", current_value);
        i++;
    
    }while(!found_root && fabs(current - previous) > epsilon && i < max_iterations);

    if(found_root) printf("\n%lf is the root.\n", current);
    else printf("\nLast reached value: %lf\n", current);

    freeFunction(function);
}





// We're using the Inverse Gauss-Jordan Method of row operations
void InverseMatrix(){
    double scale;
    int i, j, k, N;
    char found_swap;
    double** matrix;

    printf("N:\n");
    scanf("%d", &N);
    matrix = getMatrix(N, N);
    if(N == 1){ 
        printf("Inverse of 1x1 is %lf", 1/matrix[0][0]);
        freeMatrix(matrix, N);
        return;
    }

    double** inverse_matrix = createEmptyMatrix(N, N);
    // We only need to assign the '1's because we used calloc in matrix creation
    for(i = 0; i < N; i++) inverse_matrix[i][i] = 1; 

    found_swap = 1;
    for (i = 0; i < N; i++){
        // We handle it this way since we're using doubles and fixed point representation messes up values
        if(found_swap && fabs(matrix[i][i]) < 1e-12){
            found_swap = 0;
            for(j = 0; j < N; j++){
                // Handling > 0 this way because of double type's properties
                if(fabs(matrix[i][i]) > 1e-12){
                    swapRows(matrix, i, j, N);
                    swapRows(inverse_matrix, i, j, N);
                    found_swap = 1;
                }
            }
            if (!found_swap){
                printf("\nMatrix is not invertible.\n");
                freeMatrix(matrix, N);
                freeMatrix(inverse_matrix, N);
                return;
            }
        }
        scale = matrix[i][i];
        for(j = 0; j < N; j++){
            matrix[i][j] /= scale;
            inverse_matrix[i][j] /= scale;
        }
    
        for(j = 0; j < N; j++){
            if (j != i) {
                scale = matrix[j][i];
                for(k = 0; k < N; k++){
                    matrix[j][k] -= matrix[i][k] * scale;
                    inverse_matrix[j][k] -= inverse_matrix[i][k] * scale;
                }
            }
        }
    }
    printf("Operations result matrix is:\n");
    printMatrix(matrix, N, N);

    printf("Inverse matrix is:\n");
    printMatrix(inverse_matrix, N, N);

    freeMatrix(matrix, N);
    freeMatrix(inverse_matrix, N);
}



void Cholesky(){
    int i, j, k, N, input_style;
    double** A, **L, **U;
    double *B, *Y, *X;
    double total_value;

    printf("Variable count:\n");
    scanf("%d", &N);

    printf("1 = Equation\n2 = Matrix\nInput Style:\n");
    scanf("%d", &input_style);
    if(input_style == 1){
        A = getMatricisedEquation(N);
        B = malloc(N * sizeof(double));
        for(i = 0 ; i < N; i++) B[i] = A[i][N];
    }
    else if(input_style == 2){
        A = getMatrix(N, N);
        printf("Equation Results:\n");
        B = getArray(N);
    }
    else printf("Invalid style, defaulting to equation based inputting.\n");

    L = createEmptyMatrix(N, N);
    U = createEmptyMatrix(N, N);

	total_value = 0;
	for(i = 0; i < N; i++){
	    U[i][i] = 1;
	}

	for(j = 0; j < N; j++){
		for(i = j; i < N; i++){
			total_value = 0;
			for(k = 0; k < j; k++){
				total_value = total_value + L[i][k] * U[k][j];	
			}
			L[i][j] = A[i][j] - total_value;
		}

		for(i = j; i < N; i++){
			total_value = 0;
			for(k = 0; k < j; k++){
				total_value = total_value + L[j][k] * U[k][i];
			}
			U[j][i] = (A[j][i] - total_value) / L[j][j];
		}
	}
    printf("Lower matrix is:\n");
    printMatrix(L, N, N);
    printf("Upper matrix is:\n");
    printMatrix(U, N, N);

    Y = malloc(N * sizeof(double));
    X = malloc(N * sizeof(double));

    // LY=B
    for(i = 0; i < N; i++){
        total_value = 0;
        for(j = 0; j < i; j++){
            total_value += L[i][j] * Y[j];
        }
        Y[i] = (B[i] - total_value) / L[i][i];
    }
    // UX=Y
    for(i = N-1; i >= 0; i--){
        total_value = 0;
        for(j = i+1; j < N; j++){
            total_value += U[i][j] * X[j];
        }
        X[i] = (Y[i] - total_value) / U[i][i];
    }

    printf("\nVariable values:\n");
    for(i = 0; i < N; i++) printf("x%d=%lf\n", i, X[i]);
    
    free(X);
    free(Y);
    free(B);
    freeMatrix(U, N);
    freeMatrix(L, N);
    freeMatrix(A, N);
}




// Linear Gauss Seidel
void Gauss_Seidel(){
    int i, j, k, l, last_var, N, max_iterations, input_style;
    double epsilon, total_value, new_value;
    double* values, *equation_results;
    double** coefficient_matrix;
    char converged;

    printf("Variable count:\n");
    scanf("%d", &N);

    printf("1 = Equation\n2 = Matrix\nInput Style:\n");
    scanf("%d", &input_style);
    if(input_style == 1){
        coefficient_matrix = getMatricisedEquation(N);
        equation_results = malloc(N * sizeof(double));
        for(i = 0 ; i < N; i++) equation_results[i] = coefficient_matrix[i][N];
    }
    else if(input_style == 2){
        coefficient_matrix = getMatrix(N, N);
        printf("Equation Results:\n");
        equation_results = getArray(N);
    }
    else printf("Invalid style, defaulting to equation based inputting.\n");

    printf("Epsilon value:\n");
    scanf("%lf", &epsilon);
    printf("Max Iterations:\n");
    scanf("%d", &max_iterations);
    printf("Starting values:\n");
    values = getArray(N);

    diagonalDominance(coefficient_matrix, N);

    i = 0;
    do{
        converged = 1;
        printf("\nIteration %d:\n", i);
        for(k = 0; k < N; k++) printf("x%d=%lf\n", k, values[k]);

        for(j = 0; j < N; j++){
            total_value = 0;
            for(k = 0; k < N; k++){
                if(k != j) total_value += coefficient_matrix[j][k] * values[k];
            }
            new_value = (equation_results[j] - total_value) / coefficient_matrix[j][j];
            if(fabs(new_value - values[j]) > epsilon) converged = 0;
            values[j] = new_value;
        }
        
        i++;
    }while(!converged && i < max_iterations);
    printf("\nApproximate values:\n");
    for(i = 0; i < N; i++) printf("x%d=%lf\n", i, values[i]);

    freeMatrix(coefficient_matrix, N);
    free(values);
}





void NumericalDerivative(){
    double x, h;
    Function* function = getFunction();
    printf("x value:\n");
    scanf("%lf", &x);
    printf("h value:\n");
    scanf("%lf", &h);
    printf("Backward Derivative: %lf\n", numericalBackwardDerivative(function, x, h));
    printf("Central Derivative: %lf\n", numericalCentralDerivative(function, x, h));
    printf("Forward Derivative: %lf\n", numericalForwardDerivative(function, x, h));
}





void Simpson(){
    int i, n;
    double h, start, end;
    double value, total_value;
    char simpson_type;
    Function* function = getFunction();
    printf("Start x:\n");
    scanf("%lf", &start);
    printf("End x:\n");
    scanf("%lf", &end);
    printf("1 = 1/3\n2 = 3/8\nSimpson type:\n");
    scanf("%d", &simpson_type);
    if(simpson_type == 1){
        n = 1;
        while(n%2 || n == 0){
            printf("Gap count:\n");
            scanf("%d", &n);
            if(n%2) printf("Simpson 1/3 gap count need to be a multiple of 2. Enter new gap count:\n");
        }
        if(start != end){
            h = fabs(start - end) / n;
            printf("Gap value is %lf\n", h);
            total_value = solveFunction(function, start) + solveFunction(function, end);
            for(i = 1; i < n; i++){
                // Correct if even
                if(i%2 == 0) total_value += 2*solveFunction(function, start + (i*h));
                else total_value += 4*solveFunction(function, start + (i*h));
            }
            total_value *= h / 3;
            printf("\nApproximate integralization is %lf\n", total_value);
        }
        else printf("Start and end values are the same. Integral is 0");
    }
    else if(simpson_type == 2){
        n = 1;
        while(n%3 || n == 0){
            printf("Gap count:\n");
            scanf("%d", &n);
            if(n%3) printf("Simpson 1/3 gap count need to be a multiple of 3. Enter new gap count:\n");
        }
        if(start != end){
            h = fabs(start - end) / n;
            printf("Gap value is %lf\n", h);
            total_value = solveFunction(function, start) + solveFunction(function, end);
            for(i = 1; i < n; i++){
                // Correct if multiply of 3
                if(i%3 == 0) total_value += 2*solveFunction(function, start + (i*h));
                else total_value += 3*solveFunction(function, start + (i*h));
            }
            total_value *= h * (3.0/8.0);
            printf("\nApproximate integralization is %lf\n", total_value);
        }
        else printf("Start and end values are the same. Integral is 0");
    }
    freeFunction(function);
}





void Trapes(){
    int i, n;
    double h, start, end;
    double value, total_value;
    Function* function = getFunction();
    printf("Start x:\n");
    scanf("%lf", &start);
    printf("End x:\n");
    scanf("%lf", &end);
    printf("Gap count:\n");
    scanf("%d", &n);

    if(start != end){
        h = fabs(start - end) / n;
        printf("Gap value is %lf\n", h);
        total_value = 0;
        for(i = 0; i < n; i++){
            value = (solveFunction(function, start + (i+1)*h) + solveFunction(function, start + (i)*h)) * h / 2;
            printf("Trapes %d size = %lf\n", i+1, value);
            total_value += value;
        }
        printf("\nApproximate integralization is %lf\n", total_value);
    } 
    else printf("Start and end values are the same. Size is 0");
    freeFunction(function);
}




// This is the implementation for backwards gregory newton because I remember the teacher mentioning using it in the project presentation
void Gregory_Newton(){
    int i, j, n, interpolation_degree;
    double h, x0, solving_value;
    double** difference_table;
    char zero_column, *s_temp;
    char equation_string[STR_LEN];
    Function* function;

    printf("Number of points:\n");
    scanf("%d", &n);
    printf("Gap value:\n");
    scanf("%lf", &h);

    printf("x0 value:\n", i);
    scanf("%lf", &x0);
    
    difference_table = createEmptyMatrix(n, n);

    for(i = 0; i < n; i++){
        printf("y%d value:\n", i);
        scanf("%lf", &difference_table[i][0]);
    }


    interpolation_degree = 1;
    for(i = 1; i < n; i++){
        // Checks if the column is 0 to determine interpolation degree
        zero_column = 1;
        for(j = n-1; j >= i; j--){
            // The values at row n are the values we'll need to use
            difference_table[j][i] = difference_table[j][i-1] - difference_table[j-1][i-1];
            if(fabs(difference_table[j][i]) > 1e-6) zero_column = 0;
        }
        if(!zero_column) interpolation_degree++;
    }
    printf("\nBackwards Difference Table\n");
    printMatrix(difference_table, n, n);

    printf("f(x) = ");
    for(i = 0; i < interpolation_degree; i++){
        if(i != 0){
            // bd to represent backwards difference, couldnt get nabla to work 
            printf("+ bdf^%d(xn)*k", i);
            for(j = 0; j < i-1; j++){
                printf("*(k + %d)", j+1);
            }
            printf("/%d! ", i);
        }
        else printf("f(xn) ");
    }

    printf("\n\nf(x) = ");
    for(i = 0; i < interpolation_degree; i++){
        if(i != 0){
            printf("+ %lf*k", difference_table[n-1][i]);
            for(j = 0; j < i-1; j++){
                printf("*(k + %d)", j+1);
            }
            printf("/%lf ", factorial(i));
        }
        else printf("%lf ", difference_table[n-1][i]);
    }

    // Turning the resulting equation into a string so we can handle it like a function
    printf("\n\nf(x) = ");
    generateInterpolationString(equation_string, difference_table, interpolation_degree, x0, h, n);
    printf("%s", equation_string);

    s_temp = customCopyStr(equation_string, 0, strlen(equation_string));
    function = extractFunction(s_temp);
    free(s_temp);

    printf("\nEnter value to solve for:\n");
    scanf("%lf", &solving_value);

    printf("The result is:\n%lf", solveFunction(function, solving_value));
    
    freeFunction(function);
}











void freeFunction(Function* function){
    int i;
    if (function == NULL) return;
    for(i = 0; i < function->element_count; i++){
        freeElement(function->elements[i]);
    }
    free(function->elements);
    free(function);
}



void freeElement(Element* element){ 
    if (element == NULL) return;
    if(element->type != IS_CONSTANT){
        freeFunction(element->base);
        freeFunction(element->exponent);
    }
    free(element);
}



void freeMatrix(double** matrix, int N){
    int i;
    for(i = 0; i < N; i++) free(matrix[i]);
    free(matrix);
}



double** createEmptyMatrix(int N, int M){
    int i;
    double** matrix = malloc(N*sizeof(double*));
    for(i = 0; i < N; i++){
        matrix[i] = calloc(M, sizeof(double));
    }
    return matrix;
}



Function* createEmptyFunction(){
    Function* function = malloc(sizeof(Function));
    if(function == NULL){
        printf("Function memory allocation failed\n");
    }
    function->elements = NULL;
    function->element_count = 0;
    return function;
}



Element* createEmptyElement(){
    Element* element = malloc(sizeof(Element)); 
    if(element == NULL){
        printf("Element memory allocation failed\n");
    }
    element->type = IS_CONSTANT;
    element->trigo_type = SIN;
    element->operator = '+';
    element->base = NULL;
    element->exponent = NULL;
    element->coefficient = 0;
    element->value = 0;
    return element;
}




void addNewFunctionElement(Function* function, Element* element){
    Element** temp = realloc(function->elements, (function->element_count+1)*sizeof(Element*));

    if (temp == NULL) {
        printf("Memory reallocation failed\n");
        free(function->elements);
    }
    function->elements = temp;
    function->elements[function->element_count] = element;
    function->element_count++;
}



double* getArray(int N){
    int i;
    double* array = calloc(N, sizeof(double));

    for(i = 0; i < N; i++){
        printf("[%d]:\n", i);
        scanf("%lf", &array[i]);
    }
    return array;
}



double** getMatrix(int N, int M){
    int i, j;
    double** matrix = createEmptyMatrix(N, M);

    for(i = 0; i < N; i++){
        for(j = 0; j < M; j++){
            printf("[%d][%d]\n", i, j);
            scanf("%lf", &matrix[i][j]);
        }
    }
    printf("Input matrix is:\n");
    printMatrix(matrix, N, M);
    return matrix;
}



double** getMatricisedEquation(int N){
    int i, j, k, last_var, length;
    double** coefficient_matrix;
    char* equation_str = NULL;
    char* s_temp;
    char ch;
    size_t str_len = 0;
    Function* f_temp;

    coefficient_matrix = createEmptyMatrix(N, N+1);
    while((ch = getchar()) != '\n' && ch != EOF);
    for(i = 0; i < N; i++){
        printf("\n\nEquation %d:\n", i+1);
        getline(&equation_str, &str_len, stdin);
        j = 0;
        k = 0;
        last_var = 0;
        while(equation_str[j] != '='){
            if((equation_str[j] >= 'a' && equation_str[j] <= 'z') && equation_str[j] != 'e' && equation_str[j] != 'p' && equation_str[j] != 'i'){
                s_temp = customCopyStr(equation_str, last_var, j - 1);
                length = strlen(s_temp);

                if(length > 0){
                    f_temp = extractFunction(s_temp);
                    coefficient_matrix[i][k] = solveFunction(f_temp, 1);
                    freeFunction(f_temp);
                } 
                else{
                    coefficient_matrix[i][k] = 1;
                }
                free(s_temp);
                k++;
                last_var = j + 1;
            }
            j++;
        }
        s_temp = customCopyStr(equation_str, j+1, strlen(equation_str));
        coefficient_matrix[i][N] = stringToDouble(s_temp);
        free(s_temp);
    }
    return coefficient_matrix;
}



Function* getFunction(){
    char* string = NULL;
    size_t string_length = 0;
    int ch;
    // Clear input buffer
    while((ch = getchar()) != '\n' && ch != EOF);
    printf("Input the function(e.g, x^(sin(log_5 (x^3))) + log_x(sin(5x^2 + sin(5x))):\n");
    getline(&string, &string_length, stdin);    
    return extractFunction(string);
}

Function* extractFunction(char* origin_string){
    int i, j;
    char* f_string;
    char* current_function;
    int current_function_start = 0;
    char current_function_operator = '+';
    int string_length = strlen(origin_string);
    Function* function = createEmptyFunction();

    // We work on a copy so we can change it as we need
    // The copy function also gets rid of any unneccesary space and newline characters so we get cleaner results
    string_length = strlen(origin_string);
    f_string = customCopyStr(origin_string, 0, string_length);

    if(f_string[0] == '('){
        i = findParanthesesPair(f_string, 0);
        if(i == string_length-1){
            f_string[i] = ' ';
            f_string[0] = ' '; 
        }
    }
    i = 0;
    while(f_string[i] != '\0'){

        switch(f_string[i]){
            case '-':
            case '+':
            case '*':
            case '/':
            if(i == 0 || (f_string[0] == ' ' && i == 1)){
                if(f_string[i] == '+' || f_string[i] == '-'){
                    current_function_operator = f_string[i];
                    current_function_start = ++i;
                }
            }
            else{
                current_function = customCopyStr(f_string, current_function_start, i-1);
                handleNewElement(current_function, function, current_function_operator);
                free(current_function);
                current_function_operator = f_string[i];
                current_function_start = ++i;
            }
            break;

            case '(':
            i = findParanthesesPair(f_string, i);
            i++;
            break;

            default:
            i++;
        }
    }
    current_function = customCopyStr(f_string, current_function_start, i);
    handleNewElement(current_function, function, current_function_operator);
    free(current_function);
    free(f_string);
    return function;
}



void detectElementType(char* element_string, Element* element){
    int i = 0;
    while(element_string[i] != '\0' && element->type == IS_CONSTANT){
        // This is a primitive way to handle detection but as long as the inputs made are correct(which I have to pretotal_valuee), I don't foresee any potential for bugs
        switch (element_string[i]){
            case 'c':
                element->type = IS_TRIGO;
                if(element_string[i+2] == 't'){
                    element->trigo_type = COT;
                }
                else{
                    element->trigo_type = COS;
                }
                break;

            case 't':
                element->type = IS_TRIGO;
                element->trigo_type = TAN;
                break;
            case 's':
                element->type = IS_TRIGO;
                element->trigo_type = SIN;
                break;

            case 'a':
                element->type = IS_INV;
                if(element_string[i+3] == 's') element->trigo_type = SIN;
                else if(element_string[i+3] == 'c' && element_string[i+5] == 's') element->trigo_type = COS;
                else if(element_string[i+3] == 't') element->trigo_type = TAN;
                else if(element_string[i+3] == 'c' && element_string[i+5] == 't') element->trigo_type = COT;
                else printf("Unrecognised letter usage, did you input the trigonometric identifier correctly?");
                break;

            case 'l':
                element->type = IS_LOG;
                break;

            case 'x':
                element->type = IS_POLY;
                break;

            case '^':
                if(element->type != IS_POLY){
                    element->type = IS_EXP;
                }
                break;

            case '(':
                element->type = IS_GROUP;
                break;
            
            default:
            i++;
        }
    }
}



void extractElement(char* element_string, Element* element){
    int i, j, k, l;
    int element_length = strlen(element_string);
    int exponent_index = 0;
    double total_value = 0;
    char* subvalue_string;
    
    i = 0, j =0;
    switch (element->type){
        case IS_CONSTANT:
            element->value = stringToDouble(element_string);
            break;
        case IS_POLY:
            while(element_string[i] != 'x'){
                i++;
            }
            if(i != 0){
                subvalue_string = customCopyStr(element_string, 0, i-1);
                element->coefficient = stringToDouble(subvalue_string);
                free(subvalue_string);
            }
            else{
                element->coefficient = 1;
            }

            if(element_string[i+1] != '^'){
                element->exponent = extractFunction("1");
            }
            else{
                subvalue_string = customCopyStr(element_string, i+2, element_length);
                element->exponent = extractFunction(subvalue_string);
                free(subvalue_string);
            }
            break;

        case IS_EXP:
            while(element_string[i] != '^'){
                i++;
            }
            subvalue_string = customCopyStr(element_string, 0, i-1);
            if(subvalue_string[0] == 'e') element->coefficient = M_E;
            else element->coefficient = stringToDouble(subvalue_string);
            free(subvalue_string);
            subvalue_string = customCopyStr(element_string, i+1, element_length);
            element->exponent = extractFunction(subvalue_string);
            free(subvalue_string);
            break;

        case IS_LOG:
            while(element_string[i] != 'l') i++;
            // Left side of log
            subvalue_string = customCopyStr(element_string, 0, i-1);
            element->coefficient = stringToDouble(subvalue_string);
            free(subvalue_string); 

            if(element_string[i+1] != 'n'){
                // After the underscore until the parantheses
                if(element_string[i+3] == '_'){
                    while(element_string[j] != '(') j++;
                    subvalue_string = customCopyStr(element_string, i+4, j-1);
                    element->base = extractFunction(subvalue_string);
                    free(subvalue_string);
                }
                else{
                    element->base = extractFunction("10");
                    j = i + 3;
                }
            }
            else{
                element->type = IS_LN;
                j = i + 2;
            }

            // Parantheses until end, any exponents included
            subvalue_string = customCopyStr(element_string, j, element_length);
            element->exponent = extractFunction(subvalue_string);
            free(subvalue_string);
            break;
        case IS_TRIGO:
            switch (element->trigo_type){
                case SIN: while(element_string[i] != 's') i++; j = i; while(element_string[j] != 'n') j++; break;
                case COS: while(element_string[i] != 'c') i++; j = i; while(element_string[j] != 's') j++; break;    
                case TAN: while(element_string[i] != 't') i++; j = i; while(element_string[j] != 'n') j++; break;
                case COT: while(element_string[i] != 'c') i++; j = i; while(element_string[j] != 't') j++; break; 
            }
            i--;
            j++;
            subvalue_string = customCopyStr(element_string, 0, i);
            element->coefficient = stringToDouble(subvalue_string);
            free(subvalue_string); 
            subvalue_string = customCopyStr(element_string, j, element_length);
            element->base = extractFunction(subvalue_string);
            free(subvalue_string); 
            break;
        
        case IS_INV:
            while(element_string[i] != 'a') i++;
            switch (element->trigo_type){
                case SIN:  while(element_string[j] != 'n') j++; break;
                case COS:  while(element_string[j] != 's') j++; break;    
                case TAN:  while(element_string[j] != 'n') j++; break;
                case COT:  while(element_string[j] != 't') j++; break; 
            }
            i--;
            j++;
            subvalue_string = customCopyStr(element_string, 0, i);
            element->coefficient = stringToDouble(subvalue_string);
            free(subvalue_string); 
            subvalue_string = customCopyStr(element_string, j, element_length);
            element->base = extractFunction(subvalue_string);
            free(subvalue_string); 
            break;
        
        case IS_GROUP:
            while (i < element_length && element_string[i] != '(') {
                i++;
            }
            j = i;

            subvalue_string = customCopyStr(element_string, 0, j - 1);
            element->coefficient = stringToDouble(subvalue_string);
            free(subvalue_string);

            k = findParanthesesPair(element_string, j);

            exponent_index = -1;

            l = k + 1;
            while(l < element_length && element_string[l] != '^') l++;
            if(element_string[l] == '^'){
                exponent_index = l;
            }

            if(exponent_index > 0){
                subvalue_string = customCopyStr(element_string, j + 1, k - 1);
                element->base = extractFunction(subvalue_string);
                free(subvalue_string);

                subvalue_string = customCopyStr(element_string, exponent_index + 1, element_length - 1);
                element->exponent = extractFunction(subvalue_string);
                free(subvalue_string);
            }
            else{
                subvalue_string = customCopyStr(element_string, j + 1, k - 1);
                element->base = extractFunction(subvalue_string);
                free(subvalue_string);

                element->exponent = extractFunction("1");
            }
            break;
        default:
            printf("Undefined element type, did you initalize the element correctly?\n");
    }
}



void handleNewElement(char* element_string, Function* function, char operator){
    Element* element = createEmptyElement();
    element->operator = operator;
    detectElementType(element_string, element);
    extractElement(element_string, element); 
    addNewFunctionElement(function, element);
}



double solveFunction(Function* function, double x){
    int i, value_count;
    double total_value;
    double* values = malloc(function->element_count * sizeof(double));
    char* operators = malloc(function->element_count * sizeof(char));
    
    value_count = 0;
    for(i = 0; i < function->element_count; i++){
        double value = solveElement(function->elements[i], x);
        if(function->elements[i]->operator == '-') {
            operators[value_count] = '-';
        } 
        else if(function->elements[i]->operator == '+'){
            operators[value_count] = '+';
        } 
        else if(function->elements[i]->operator == '*'){
            operators[value_count] = '*';
        } 
        else if(function->elements[i]->operator == '/'){
            operators[value_count] = '/';
        }
        
        if(i == 0 && function->elements[0]->operator == '-'){
            values[value_count] = -value;
        } 
        else{
            values[value_count] = value;
        }
        
        value_count++;
    }
    
    i = 1;
    while(i < value_count){
        if(operators[i] == '*'){
            values[i-1] = values[i-1] * values[i];

            for(int j = i; j < value_count - 1; j++) {
                values[j] = values[j+1];
                operators[j] = operators[j+1];
            }
            value_count--;
        }
        else if(operators[i] == '/'){
            if(values[i] == 0) {
                printf("Division by 0, undefined behavior not allowed. Disregarding element.\n");
                for(int j = i; j < value_count - 1; j++) {
                    values[j] = values[j+1];
                    operators[j] = operators[j+1];
                }
                value_count--;
            } 
            else{
                values[i-1] = values[i-1] / values[i];
                
                for(int j = i; j < value_count - 1; j++) {
                    values[j] = values[j+1];
                    operators[j] = operators[j+1];
                }
                value_count--;
            }
        }
        else {
            i++;
        }
    }

    total_value = values[0];
    for(i = 1; i < value_count; i++) {
        if(operators[i] == '+') {
            total_value += values[i];
        } else if(operators[i] == '-') {
            total_value -= values[i];
        }
    }
    
    free(values);
    free(operators);
    return total_value;
}



double solveElement(Element* element, double x){
    double value;
    double exponent_value;
    double base_value;
    switch (element->type){
        case IS_CONSTANT:
            value = element->value;
            break;
        
        case IS_POLY:
            exponent_value = solveFunction(element->exponent, x);
            value = poly(element->coefficient, x, exponent_value);
            // Maybe I'll add handling for non integers in the future 
            break;

        case IS_EXP:
            exponent_value = solveFunction(element->exponent, x);
            value = pow(element->coefficient, exponent_value);
            break;

        case IS_LOG:
            value = log_base(solveFunction(element->exponent, x), solveFunction(element->base, x));
            value *= element->coefficient;
            break;

        case IS_LN:
            value = ln(solveFunction(element->exponent, x));
            value *= element->coefficient;
            break;

        case IS_TRIGO:
            base_value = solveFunction(element->base, x);
            switch(element->trigo_type){
                case SIN: value = sin(base_value); break;
                case COS: value = cos(base_value); break;
                case TAN: value = tan(base_value); break;
                case COT: value = cot(base_value); break;
            }
            break;
        
        case IS_INV:
            base_value = solveFunction(element->base, x);
            switch(element->trigo_type){
                case SIN: value = asin(base_value); break;
                case COS: value = acos(base_value); break;
                case TAN: value = atan(base_value); break;
                case COT: value = acot(base_value); break;
            }
            break;
        
        case IS_GROUP:
            exponent_value = solveFunction(element->exponent, x);
            base_value = solveFunction(element->base, x);
            value = poly(1, base_value, exponent_value) * element->coefficient;
            break;

        default:
            printf("Undefined element type, did you initalize the element correctly?\n");
    }
    return value;
}



void printMatrix(double** matrix, int N, int M){
    int i, j;
    for(i = 0; i < N; i++){
        printf("|");
        for(j = 0; j < M; j++){
            printf("%lf|",matrix[i][j]);
        }
        printf("\n");
    }
}



// I wasn't sure if we were allowed to use the string.h library so I made this function
// But since it helps with removing spaces and stray newlines I utilized this version mostly
// I believe this function is implemented correctly functionally wise therefore I see no problem
char* customCopyStr(char* string, int index1, int index2){
    int i, j = 0;
    char* copied_into;
    if(index1 <= index2){
        copied_into = calloc(index2 - index1 + 2, sizeof(char));
        for(i = index1; i <= index2 && string[i] != '\0'; i++){
            if(string[i] != ' ' && string[i] != '\n'){
                copied_into[j] = string[i];
                j++;
            }
        }
        copied_into[j] = '\0';
    }
    else{
        copied_into = calloc(1, sizeof(char));
        copied_into[0] = '\0';
    }
    return copied_into;
}



double stringToDouble(char* string){
    double total_value = 0, float_value;
    int i = 0, j = 0;
    int dot_index;

    if(string == NULL || string[0] == '\0') return 1.0;
    if(string[0] == 'e') return M_E;
    else if(string[0] == 'p')
        if(string[1] == 'i') 
            return M_PI;

    while(string[i] != '\0' && string[i] != '.'){
        total_value *= 10;
        total_value += string[i] - '0';
        i++;
    }

    if(string[i] == '.'){
        dot_index = i++;
        while(string[i] != '\0'){
            float_value = string[i] - '0';
            for(j = 0; j < i - dot_index; j++){
                float_value /= 10;
            }
            total_value += float_value;
            i++;
        }
    }
    return total_value;
}



char* doubleToString(double dbl){
    int i, j;
    long long int int_part;
    double float_part;
    char temp, is_neg;
    char* string = calloc(20, sizeof(char)); // 20 because doubles are at maximum 17 digits

    i = 0;
    is_neg = 0;
    if(dbl < 0){
        string[0] = '-';
        dbl *= -1;
        is_neg = 1;
        i++;
    }

    int_part = (long long int)dbl;
    float_part = dbl - int_part;

    while(int_part >= 1){
        string[i] = '0' + (int_part % 10);
        int_part /= 10;
        i++;
    }
    
    // The digits are ordered backwards so we need to correct it
    if(is_neg) j = 1;
    else j = 0;
    for(j; j < i/2; j++){
        temp = string[j];
        string[j] = string[i-1-j];
        string[i-1-j] = temp;
    }

    string[i] = '.';
    // +7 to signify 6 decimal precision
    for(j = i+1; j < 19 && j < i+7; j++){
        float_part *= 10;
        string[j] = '0' + (int)float_part;
        float_part -= (int)float_part;
    }

    string[j] = '\0';

    return string;
}



int findParanthesesPair(char* string, int index){
    int parantheses_count = 1;
    while(parantheses_count != 0 && string[index] != '\0'){
        index++;
        if(string[index] == ')') parantheses_count--;
        if(string[index] == '(') parantheses_count++;
    }
    if(parantheses_count != 0){
        printf("Did not find matching closing bracket.\n");
    }
    return index;
}



void diagonalDominance(double** matrix, int N){
    int i, j;
    for(i = 0; i < N; i++){
        for(j = i+1; j < N; j++){
            if(matrix[i][j] > matrix[i][i]) swapRows(matrix, i, j, N);
        }
    }
}



void swapRows(double** matrix, int row1, int row2, int N){
    int i;
    for(i = 0; i < N; i++){
        double temp = matrix[row1][i];
        matrix[row1][i] = matrix[row2][i];
        matrix[row2][i] = temp;
    }
}



// We use a central 5 point derivation for accuracy in external methods
double fivePointDerivative(Function* function, double x){
    double h = 0.00001;
    double back_p2 = solveFunction(function, x - 2*h);
    double back_p1 = solveFunction(function, x - h);
    double front_p1 = solveFunction(function, x + h);
    double front_p2 = solveFunction(function, x + 2*h);
    return (back_p2 - 8*back_p1 + 8*front_p1 - front_p2) / (12*h);
}



double numericalBackwardDerivative(Function* function, double x, double h){
    return (solveFunction(function, x) - solveFunction(function, x - h)) / h;
}



double numericalCentralDerivative(Function* function, double x, double h){
    return (solveFunction(function, x + h) - solveFunction(function, x - h)) / (2*h);
}



double numericalForwardDerivative(Function* function,double x, double h){
    return (solveFunction(function, x + h) - solveFunction(function, x)) / h;
}



void generateInterpolationString(char* equation_string, double** difference_table, int interpolation_degree, double x0, double h, int n){
    int i, j;
    char* s_temp;
    equation_string[0] = '\0';
    for(i = 0; i < interpolation_degree; i++){
        if(i != 0){
            strcat(equation_string, "+(");

            s_temp = doubleToString(difference_table[n-1][i]);
            strcat(equation_string, s_temp);
            free(s_temp);

            strcat(equation_string, "*(((x-");

            s_temp = doubleToString(x0 + (n-1)*h);
            strcat(equation_string, s_temp);
            free(s_temp);

            strcat(equation_string, ")/");
            
            s_temp = doubleToString(h);
            strcat(equation_string, s_temp);
            free(s_temp);

            strcat(equation_string, ")");

            for(j = 0; j < i-1; j++){
                strcat(equation_string, "*(((x-");

                s_temp = doubleToString(x0 + (n-1)*h);
                strcat(equation_string, s_temp);
                free(s_temp);

                strcat(equation_string, ")/");

                s_temp = doubleToString(h);
                strcat(equation_string, s_temp);
                free(s_temp);

                strcat(equation_string, ")+");

                s_temp = doubleToString(j+1);
                strcat(equation_string, s_temp);
                free(s_temp);

                strcat(equation_string, ")");
            }
            strcat(equation_string, "/");

            s_temp = doubleToString(factorial(i));
            strcat(equation_string, s_temp);
            free(s_temp);

            strcat(equation_string, "))");
        }
        else{
            s_temp = doubleToString(difference_table[n-1][i]);
            strcat(equation_string, s_temp);
            free(s_temp);
        }
    }
}




double factorial(double x){
    int i;
    double result = 1;
    for(i = 1; i <= x; i++){
        result *= i;
    }
    return result;
}



double poly(double coefficient, double x, double exponent){
    return coefficient * pow(x, exponent);
}



double ln(double x){
    int i;
    double y = (x - 1) / (x + 1);
    double y2 = y * y;
    double result = 0;
    double term = y;

    for (i = 1; i < 100; i += 2) {
        result += term / i;
        term *= y2;
    }

    return 2 * result;
}



double log_base(double x, double base){
    double result;
    if (base <= 0.0 || base == 1) {
        printf("Invalid base for log: base must be > 0 and not 1\n");
        return 0;
    }
    else if (x <= 0.0) {
        printf("Invalid input for log: input must be > 0\n");
        return 0;
    }
    else{
        return ln(x) / ln(base);
    }
}



double cot(double x){
    return cos(x)/sin(x);
}



double acot(double x){
    if (x == 0.0) return M_PI/2.0;
    else return atan(1/x);
}