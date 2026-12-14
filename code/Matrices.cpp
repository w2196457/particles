#include "Matrices.h"

namespace Matrices
{
	Matrix::Matrix(int _rows, int _cols)
	{
		rows = _rows;
		cols = _cols;
		a.resize(rows);

		for (size_t i = 0; i < rows; i++) {
			a.at(i).resize(cols);
		}

		for (size_t i = 0; i < rows; i++) {
			for (size_t j = 0; j < cols; j++) {
				a.at(i).at(j) = 0;
			}
		}
	}

	Matrix operator+(const Matrix& a, const Matrix& b)
	{

		if ((a.getRows() != b.getRows()) || (a.getCols() != b.getCols())) {
			throw runtime_error("Error: dimensions must agree");
		}

		Matrix c(a.getRows(), a.getCols());

		for (size_t i = 0; i < a.getRows(); i++) {
			for (size_t j = 0; j < a.getCols(); j++) {
				c(i, j) = a(i, j) + b(i, j);
			}
		}

		return c;
	}

	Matrix operator*(const Matrix& a, const Matrix& b)
	{
		if (a.getCols() != b.getRows()) {
			throw runtime_error("Error: dimensions must agree");
		}

		Matrix c(a.getRows(), b.getCols());

		for (size_t i = 0; i < a.getRows(); i++) {
			for (size_t k = 0; k < b.getCols(); k++) {
				double sum = 0;
				for (size_t j = 0; j < a.getCols(); j++) {
					sum += a(i, j) * b(j, k);
				}
				c(i, k) = sum;
			}
		}
		return c;
	}

	bool operator==(const Matrix& a, const Matrix& b)
	{
		if ((a.getRows() != b.getRows()) || (a.getCols() != b.getCols())) {
			return false;
		}

		for (size_t i = 0; i < a.getRows(); i++) {
			for (size_t j = 0; j < a.getCols(); j++) {
				if (abs(a(i, j) - b(i, j)) >= 0.001) {
					return false;
				}
			}
		}
		return true;
	}

	bool operator!=(const Matrix& a, const Matrix& b)
	{
		return !(a == b);
	}
	ostream& operator<<(ostream& os, const Matrix& a) 
	{
		for (size_t i = 0; i < a.getRows(); i++) {
			for (size_t j = 0; j < a.getCols(); j++) {
				os << a(i, j);
				if (j < a.getCols() - 1) {
					os << ' ';
				}
			}
			os << '\n';
		}
		return os;
	}
	 
	RotationMatrix::RotationMatrix(double theta) : Matrix(2,2)
	{
		a.at(0).at(0) = cos(theta);
		a.at(0).at(1) = -sin(theta);
		a.at(1).at(0) = sin(theta);
		a.at(1).at(1) = cos(theta);
	}

	ScalingMatrix::ScalingMatrix(double c) : Matrix(2, 2)
	{
		a.at(0).at(0) = c;
		a.at(0).at(1) = 0;
		a.at(1).at(0) = 0;
		a.at(1).at(1) = c;
	}

	TranslationMatrix::TranslationMatrix(double xShift, double yShift, int nCols) : Matrix(2, nCols)
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < nCols; j++)
			{
				if (i == 0)
				{
					a.at(i).at(j) = xShift;
				}
				else
				{
					a.at(i).at(j) = yShift;
				}
			}
		}
	}
}