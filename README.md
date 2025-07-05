# s21_matrix

A static C library for numerical matrix operations, implementing `s21_matrix.h`.

## Overview

`s21_matrix` provides the core building blocks for working with dense matrices of
`double` values: creation and destruction, comparison, arithmetic, and linear
algebra routines (determinant, complements, inverse). It is written in C11,
follows the [Google C++ style guide](https://google.github.io/styleguide/cppguide.html),
and ships as a static archive `s21_matrix.a`.

## Matrix type

```c
typedef struct matrix_struct {
  double** matrix;
  int rows;
  int columns;
} matrix_t;
```

## Return codes

Every operation (except comparison) returns a status code:

| Code | Meaning                                                      |
|------|--------------------------------------------------------------|
| 0    | OK                                                           |
| 1    | Invalid matrix (null pointer, non-positive dimensions)      |
| 2    | Calculation error (size mismatch, non-square where required)|

Comparison returns `SUCCESS` (1) / `FAILURE` (0). Comparisons and results are
accurate to 6 decimal places.

## API

```c
int  s21_create_matrix(int rows, int columns, matrix_t *result);
void s21_remove_matrix(matrix_t *A);
int  s21_eq_matrix(matrix_t *A, matrix_t *B);
int  s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int  s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int  s21_mult_number(matrix_t *A, double number, matrix_t *result);
int  s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int  s21_transpose(matrix_t *A, matrix_t *result);
int  s21_calc_complements(matrix_t *A, matrix_t *result);
int  s21_determinant(matrix_t *A, double *result);
int  s21_inverse_matrix(matrix_t *A, matrix_t *result);
```

| Function           | Description                                          |
|--------------------|------------------------------------------------------|
| `create_matrix`    | Allocate an `rows × columns` matrix (zero-filled).   |
| `remove_matrix`    | Free a matrix and reset its fields.                  |
| `eq_matrix`        | Compare two matrices for equality.                   |
| `sum_matrix`       | Element-wise addition (same dimensions).             |
| `sub_matrix`       | Element-wise subtraction (same dimensions).          |
| `mult_number`      | Multiply every element by a scalar.                  |
| `mult_matrix`      | Matrix product (`A.columns == B.rows`).              |
| `transpose`        | Swap rows and columns.                                |
| `calc_complements` | Matrix of algebraic complements (square only).       |
| `determinant`      | Determinant of a square matrix.                      |
| `inverse_matrix`   | Inverse via adjugate; fails when `det == 0`.         |

## Build

Requires `gcc` and the [Check](https://libcheck.github.io/check/) unit-testing
framework.

```sh
make             # build s21_matrix.a
make test        # run unit tests (Check + ASan/UBSan + leak checks)
make gcov_report # generate an HTML coverage report
make clean       # remove build artifacts
```

## Testing

Unit tests use the Check framework and cover at least 80% of each function,
verified with `gcov`. Run `make gcov_report` for an HTML coverage report.
