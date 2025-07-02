#include "s21_matrix.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

void CreateMatrixColumn(int rows, int columns, matrix_t* result,
                        int* err_code) {
  for (int i = 0; i < rows && *err_code == CALC_SUCCESS; i++) {
    if (!(result->matrix[i] = calloc(columns, sizeof(double)))) {
      for (int j = i - 1; j >= 0; j--) free(result->matrix[j]);
      free(result->matrix);
      *err_code = CALC_INCORRECT_MATRIX;
    }
  }
}

int s21_create_matrix(int rows, int columns, matrix_t* result) {
  if (!result) return CALC_INCORRECT_MATRIX;
  int err_code = CALC_SUCCESS;

  if (rows <= 0 || columns <= 0 ||
      !(result->matrix = calloc(rows, sizeof(double*))))
    err_code = CALC_INCORRECT_MATRIX;
  else
    CreateMatrixColumn(rows, columns, result, &err_code);
  if (err_code == CALC_SUCCESS) {
    result->rows = rows;
    result->columns = columns;
  } else {
    result->matrix = NULL;
    result->rows = 0;
    result->columns = 0;
  }
  return err_code;
}

void s21_remove_matrix(matrix_t* A) {
  if (A) {
    if (A->matrix) {
      for (int i = 0; i < A->rows; i++) free((A->matrix)[i]);
      free(A->matrix);
      A->matrix = NULL;
    }
    A->rows = 0;
    A->columns = 0;
  }
}

int s21_eq_matrix(matrix_t* A, matrix_t* B) {
  if (!A || !B || !A->matrix || !B->matrix || A->rows <= 0 || A->columns <= 0 ||
      B->rows <= 0 || B->columns <= 0 || A->rows != B->rows ||
      A->columns != B->columns)
    return FAILURE;

  int err_code = SUCCESS;
  for (int i = 0; i < A->rows && err_code == SUCCESS; i++) {
    for (int j = 0; j < A->columns && err_code == SUCCESS; j++) {
      if (!(fabs(A->matrix[i][j] - B->matrix[i][j]) <= 0.9999999999e-6))
        err_code = FAILURE;
    }
  }
  return err_code;
}

int s21_sum_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
  if (!A || !B || !A->matrix || !B->matrix || A->rows <= 0 || A->columns <= 0 ||
      B->rows <= 0 || B->columns <= 0)
    return CALC_INCORRECT_MATRIX;
  if (A->rows != B->rows || A->columns != B->columns) return CALC_ERROR;

  int err_code = s21_create_matrix(A->rows, A->columns, result);

  if (err_code == CALC_SUCCESS)
    for (int i = 0; i < result->rows; i++)
      for (int j = 0; j < result->columns; j++)
        result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];

  return err_code;
}

int s21_sub_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
  if (!A || !B || !A->matrix || !B->matrix || A->rows <= 0 || A->columns <= 0 ||
      B->rows <= 0 || B->columns <= 0)
    return CALC_INCORRECT_MATRIX;
  if (A->rows != B->rows || A->columns != B->columns) return CALC_ERROR;

  int err_code = s21_create_matrix(A->rows, A->columns, result);

  if (err_code == CALC_SUCCESS)
    for (int i = 0; i < result->rows; i++)
      for (int j = 0; j < result->columns; j++)
        result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];

  return err_code;
}

int s21_mult_matrix(matrix_t* A, matrix_t* B, matrix_t* result) {
  if (!A || !B || !A->matrix || !B->matrix || A->rows <= 0 || A->columns <= 0 ||
      B->rows <= 0 || B->columns <= 0)
    return CALC_INCORRECT_MATRIX;
  if (A->columns != B->rows) return CALC_ERROR;

  int err_code = s21_create_matrix(A->rows, B->columns, result);

  for (int i = 0; i < result->rows && err_code == CALC_SUCCESS; i++)
    for (int j = 0; j < result->columns; j++)
      for (int k = 0; k < A->columns; k++)
        result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];

  return err_code;
}

int s21_mult_number(matrix_t* A, double number, matrix_t* result) {
  if (!A || !A->matrix || A->rows <= 0 || A->columns <= 0)
    return CALC_INCORRECT_MATRIX;

  int err_code = s21_create_matrix(A->rows, A->columns, result);

  if (err_code == CALC_SUCCESS)
    for (int i = 0; i < result->rows; i++)
      for (int j = 0; j < result->columns; j++)
        result->matrix[i][j] = A->matrix[i][j] * number;

  return err_code;
}

int s21_transpose(matrix_t* A, matrix_t* result) {
  if (!A || !A->matrix || A->rows <= 0 || A->columns <= 0)
    return CALC_INCORRECT_MATRIX;

  int err_code = s21_create_matrix(A->columns, A->rows, result);

  if (err_code == CALC_SUCCESS)
    for (int i = 0; i < result->rows; i++)
      for (int j = 0; j < result->columns; j++)
        result->matrix[i][j] = A->matrix[j][i];

  return err_code;
}

int FillMinorMatrix(int I, int J, matrix_t* A, matrix_t* minor_matrix) {
  int err_code = s21_create_matrix(A->rows - 1, A->columns - 1, minor_matrix);
  if (err_code == CALC_SUCCESS)
    for (int i = 0, k = 0; i < A->rows; ((i != I) ? k++ : 0), i++)
      for (int j = 0, l = 0; j < A->columns; ((j != J) ? l++ : 0), j++)
        ((i != I) && (j != J)) ? minor_matrix->matrix[k][l] = A->matrix[i][j]
                               : 0;
  return err_code;
}

int CalcComplement(int I, int J, matrix_t* A, double* result) {
  int err_code = CALC_SUCCESS;
  if (A->rows == 1)
    *result = 1;
  else if (A->rows == 2)
    *result = A->matrix[1 - I][1 - J] * pow(-1, I + J);
  else {
    matrix_t minor_matrix;
    err_code = FillMinorMatrix(I, J, A, &minor_matrix);
    if (err_code == CALC_SUCCESS) {
      *result = 0;
      double complement = 0;
      for (int i = 0; i < minor_matrix.rows &&
                      (err_code = CalcComplement(i, 0, &minor_matrix,
                                                 &complement)) == CALC_SUCCESS;
           i++)
        *result += minor_matrix.matrix[i][0] * complement;
      *result *= pow(-1, I + J);
      s21_remove_matrix(&minor_matrix);
    }
  }
  return err_code;
}

int s21_calc_complements(matrix_t* A, matrix_t* result) {
  if (!A || !A->matrix || A->rows <= 0 || A->columns <= 0)
    return CALC_INCORRECT_MATRIX;
  if (A->columns != A->rows) return CALC_ERROR;

  int err_code = s21_create_matrix(A->columns, A->rows, result);

  for (int i = 0; i < A->rows && err_code == CALC_SUCCESS; i++)
    for (int j = 0; j < A->columns && err_code == CALC_SUCCESS; j++) {
      err_code = CalcComplement(i, j, A, &result->matrix[i][j]);
    }
  return err_code;
}

int s21_determinant(matrix_t* A, double* result) {
  if (!A || !A->matrix || A->rows <= 0 || A->columns <= 0)
    return CALC_INCORRECT_MATRIX;
  if (A->columns != A->rows) return CALC_ERROR;

  int err_code = CALC_SUCCESS;
  *result = 0;
  double complement = 0;
  for (int i = 0; i < A->rows && (err_code = CalcComplement(
                                      i, 0, A, &complement)) == CALC_SUCCESS;
       i++)
    *result += A->matrix[i][0] * complement;

  return err_code;
}

int s21_inverse_matrix(matrix_t* A, matrix_t* result) {
  if (!A || !A->matrix || A->rows <= 0 || A->columns <= 0)
    return CALC_INCORRECT_MATRIX;

  int err_code = CALC_SUCCESS;
  double determinant = 0;
  matrix_t complements = {0};

  if (A->columns != A->rows)
    err_code = CALC_ERROR;
  else if ((err_code = s21_determinant(A, &determinant)) != CALC_SUCCESS) {
  } else if (fabs(determinant) < 1e-6)
    err_code = CALC_ERROR;
  else if ((err_code = s21_calc_complements(A, &complements)) != CALC_SUCCESS) {
  } else if ((err_code = s21_transpose(&complements, result)) != CALC_SUCCESS) {
  } else
    for (int i = 0; i < result->rows; i++)
      for (int j = 0; j < result->columns; j++)
        result->matrix[i][j] *= 1 / determinant;

  s21_remove_matrix(&complements);

  return err_code;
}
