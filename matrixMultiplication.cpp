// Learned matrixes/matrix multiplication today, just wanted to write multiplication code
struct Matrix {
public:
	float* data;
	int rows;
	int columns;

	float& at(int r, int c) {
		if (r < 0 || r >= rows || c >= columns || c < 0) {
			throw std::out_of_range("Matrix index out of bounds");
		}
		return data[r * columns + c];
	}
	std::vector<float> getRow(int r) {
		std::vector<float> out(columns);
		for (int i = 0; i < columns; i++) {
			out[i] = data[r * columns + i];
		}
		return out;	
	}
	std::vector<float> getCol(int c) {
		std::vector<float> out(rows);
		for (int i = 0; i < rows; i++) {
			out[i] = data[i * columns + c];
		}
		return out;
	}
	void copy(float* cpy) {
		for (int i = 0; i < rows * columns; i++) {
			data[i] = cpy[i];
		}
	}

	Matrix(){
		rows = 0;
		columns = 0;
		data = new float[0];
	}
	Matrix(int r, int c) : rows(r), columns(c){
		data = new float[rows * columns];
	}
	Matrix(const Matrix& other) : rows(other.rows), columns(other.columns) {
		data = new float[rows * columns];
		for (int i = 0; i < columns * rows; i++) {
			data[i] = other.data[i];
		}
	}
	Matrix& operator=(const Matrix& other) {
		if (this == &other)	return *this;
		
		delete[] data;

		rows = other.rows;
		columns = other.columns;

		data = new float[rows * columns];
		for (int i = 0; i < columns * rows; i++) {
			data[i] = other.data[i];
		}
		return *this;
	}
	~Matrix(){
		delete[] data;
	}
};

float dot(const std::vector<float>& row, const std::vector<float>& col) {
	float sum = 0;
	for (int i = 0; i < row.size(); i++)
		sum += row[i] * col[i];
	return sum;
}

Matrix multiply(Matrix& a, Matrix& b) {
	if (a.columns != b.rows)
		throw std::invalid_argument("Matrix dimensions do not match");

	Matrix out(a.rows, b.columns);

	for (int i = 0; i < a.rows; i++) {
		std::vector<float> row = a.getRow(i);
		for (int j = 0; j < b.columns; j++) {
			std::vector<float> col = b.getCol(j);
			out.at(i, j) = dot(row, col);
		}
	}

	return out;
}
