#include <iostream>
#include <cmath>

using namespace std;

class matrix{
    private:
        int m,n;
        int** mat;
    public:
        matrix(int,int);
        matrix(double);
        matrix(double*, int);
        matrix(int, double*);
        matrix(const char*);
        matrix();
        matrix(const matrix&);
        matrix(matrix&&);
        ~matrix();
        matrix& operator=(const matrix&);
        matrix& operator=(matrix&&);
        
        
        static matrix identity(int);
        static matrix diagonal(double*,int);
        int rows();
        int columns();
        void set(int, int, double);
        matrix operator[](int);
        matrix operator()(int,int);
        matrix operator*(double);
        matrix& operator*=(double);
        friend std::ostream& operator<<(std::ostream& os, const matrix& mat);
        matrix operator+(const matrix&) const;
        matrix& operator+=(const matrix&);
        matrix operator-(const matrix&) const;
        matrix& operator-=(const matrix&);
        matrix operator*(const matrix&) const;
        matrix& operator*=(const matrix&);
        matrix operator-();
        bool operator==(const matrix&) const;
        bool operator!=(const matrix&);
        matrix operator|(const matrix&);
        matrix operator/(const matrix&);
        matrix operator~();
        double determinant();
    };

matrix::matrix(int m, int n){
    this->m=m;
    this->n=n;
    mat = new int*[m];
    for(int i=0;i<m;i++)
        mat[i]=new int[n];
}

matrix::matrix(double val) {
    this->m = 1;
    this->n = 1;
    this->mat = new int*[1];  
    this->mat[0] = new int[1]; 
    this->mat[0][0] = static_cast<int>(val); 
}

matrix::matrix(double* mat, int m){
    this->m=m;
    this->n=1;
    this->mat=new int*[m];
    for(int i=0;i<m;i++)
        this->mat[i]=new int[1];
    for(int i=0;i<m;i++)
    this->mat[i][0]=mat[i];
}

matrix::matrix(int m, double* mat){
    this->m=m;
    this->n=1;
    this->mat=new int*[m];
    for(int i=0;i<m;i++)
        this->mat[i]=new int[1];
    for(int i=0;i<m;i++)
    this->mat[i][0]=mat[i];
}

matrix::matrix(const char* filename){
    FILE* fp=fopen(filename,"r");
    fscanf(fp,"%d %d",&m,&n);
    mat=new int*[m];
    for(int i=0;i<m;i++)
        mat[i]=new int[n];
    for(int i=0;i<m;i++)
    for(int j=0;j<n;j++)
        fscanf(fp,"%d",&mat[i][j]);
    fclose(fp);
    return;

}

matrix matrix::operator*(double val) {
    matrix result(m, n);  

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            result.mat[i][j] = this->mat[i][j] * val;  
    return result;
}

matrix& matrix::operator*=(double val) {  
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            this->mat[i][j] *= val;  
    return *this; 
}


std::ostream& operator<<(std::ostream& os, const matrix& mat) {
    os << mat.m << " " << mat.n << std::endl;
    for (int i = 0; i < mat.m; i++) {
        for (int j = 0; j < mat.n; j++) {
            os << mat.mat[i][j] << " ";
        }
        os << std::endl;
    }
    return os;
}


matrix matrix::operator+(const matrix& other) const {
    matrix result(m, n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            result.mat[i][j] = this->mat[i][j] + other.mat[i][j]; 
    return result;
}


matrix& matrix::operator+=(const matrix& other) {
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            this->mat[i][j] += other.mat[i][j];
    return *this;
}



matrix matrix::operator-(const matrix& other) const {
    matrix result(m, n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            result.mat[i][j] = this->mat[i][j] - other.mat[i][j];
    return result;
}


matrix& matrix::operator-=(const matrix& other) {
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            this->mat[i][j] -= other.mat[i][j];
    return *this;
}


matrix matrix::operator*(const matrix& other) const {
    if (n != other.m) {
        throw std::invalid_argument("Matrix dimensions must match for multiplication.");
    }

    matrix result(m, other.n);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < other.n; j++)
            for (int k = 0; k < n; k++)
                result.mat[i][j] += this->mat[i][k] * other.mat[k][j];
    return result;
}


matrix& matrix::operator*=(const matrix& other) {
    *this = *this * other;  
    return *this;
}


matrix matrix::operator-() {
    matrix mat(m, n);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            mat.mat[i][j] = -this->mat[i][j];
        }
    }
    return mat;
}


bool matrix::operator==(const matrix& mat) const {
    if (m != mat.m || n != mat.n)
        return false;
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (this->mat[i][j] != mat.mat[i][j]) 
                return false;
        }
    }
    return true;
}

bool matrix::operator!=(const matrix& mat){
    return !(*this==mat);
}

matrix matrix::operator|(const matrix& mat) {
    matrix result(m + mat.m, n);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            result.mat[i][j] = this->mat[i][j];
        }
    }

    for (int i = 0; i < mat.m; i++) {
        for (int j = 0; j < n; j++) {
            result.mat[i + m][j] = mat.mat[i][j];
        }
    }

    return result; 
}

matrix matrix::operator/(const matrix& mat) {
    matrix result(m, n);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (mat.mat[i][j] != 0) {
                result.mat[i][j] = this->mat[i][j] / mat.mat[i][j];  
            } else {
                result.mat[i][j] = 0;  
            }
        }
    }

    return result;  
}


matrix matrix::operator~() {
    matrix result(n, m);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            result.mat[j][i] = this->mat[i][j];  
        }
    }

    return result;  
}


double matrix::determinant(){
    if(m!=n)
        return 0;
    if(m==1)
        return mat[0][0];
    double det=0;
    for(int i=0;i<m;i++){
        matrix submat(m-1,n-1);
        for(int j=1;j<m;j++){
            for(int k=0;k<i;k++){
                submat.mat[j-1][k]=mat[j][k];
            }
            for(int k=i+1;k<n;k++){
                submat.mat[j-1][k-1]=mat[j][k];
            }
        }
        det+=pow(-1,i)*mat[0][i]*submat.determinant();
    }
    return det;
    
}


int main(){
    matrix a;
    matrix b(10,20);
    matrix c(10);
    matrix d(10,10);
    matrix e(10,10);
    matrix f(10,10);
    matrix g(10,10);
    matrix h (5);
    
}
