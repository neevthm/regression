#include <vector>
#include <iostream>

using namespace std;
using vvd = vector<vector<double>>;
using vd = vector<double>;

double cost(vvd& points, double m, double b){
    //the line is y=mx+b
    
    double cost = 0;
    for(int i=0; i<points.size(); i++){
        double x = points[i][0];
        double y = points[i][1];
        cost += pow((y - (m*x + b)),2);
    }
    return cost;
}

int main(){
    //vvd points = {{0.2, 5.9}, {0.3, 2.5}, {0.3, 4.8}, {0.9, 10.5}, {1.3, 10.4}, {1.9, 10.0}, {2.2, 10.4}, {2.2, 11.3}, {2.2, 11.8}, {2.3, 11.9}, {2.3, 14.9}, {2.6, 10.7}, {3.8, 15.5}, {4.3, 18.4}, {4.4, 17.1}, {5.0, 17.9}, {7.2, 26.6}, {7.6, 29.4}, {7.9, 29.4}, {8.4, 28.2}};
    vvd points = {{0.4, 33.6}, {0.8, 28.0}, {1.4, 27.7}, {1.6, 23.5}, {1.8, 26.4}, {2.4, 28.7}, {2.7, 23.4}, {3.1, 17.9}, {3.2, 24.4}, {3.8, 26.2}, {4.3, 16.4}, {4.6, 16.2}, {5.0, 21.8}, {5.1, 25.8}, {5.6, 15.7}, {6.1, 13.7}, {7.2, 21.3}, {7.6, 15.7}, {8.4, 12.7}, {8.8, 9.1}, {8.9, 14.1}, {9.0, 7.0}, {9.1, 5.6}, {9.2, 10.7}, {9.2, 12.9}, {9.5, 6.8}, {9.6, 12.1}, {9.6, 14.3}, {9.8, 6.8}, {9.9, 14.2}};
    //starting values do not make much difference, but cannot take 0 else denominator undefined
    double m=0.01; double b=0.01;
    
    //stores the past values of m and b to calculate the derivative
    vd pastm={0};
    vd pastb={0};

    //step of each descent
    double k=0.0001;

    for(int i=0; ; i++){
        //end loop if the values reach saturation
	    if( abs(m-pastm[i]) < 1e-7 && abs(b-pastb[i]) < 1e-7 ){
            cout << "Gradient descent ran " << i << " times\n";
            cout << "The equation of the least squares line is: y = " << m << "x + " <<b;
            break;
        }

        cout << m << " " << b << "\n";

	    //derivative calculation
        double dcdm = (cost(points,m,b)-cost(points,pastm[i],b)) / (m-pastm[i]);
        double dcdb = (cost(points,m,b)-cost(points,m,pastb[i])) / (b-pastb[i]);

	    //add m to the past values vector
        pastm.push_back(m);
        pastb.push_back(b);

	    //update them
        m = m - k*dcdm;
        b = b - k*dcdb;
    }
}
