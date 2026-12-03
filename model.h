#ifndef MODEL_H
#define MODEL_H
#include <algorithm>
#include <QObject>
#include <QSettings>
#include <QDebug>
class model: public QObject
{
    Q_OBJECT
private :
    int a = 0;
    int b =0;
    int c = 0;

    static constexpr int MIN = 0;
    static constexpr int MAX = 100;


signals:
    void changed(int a, int b, int c);
    void updateForm();
public:
    explicit model(QObject *p = nullptr): QObject(p), a(0),b(0),c(0) {}

    int getA() const {return a;}
    int getB() const {return b;}
    int getC() const {return c;}

    void setA(int val){
        int newA, newC, newB;
        newA = std::clamp(val, MIN, MAX);
        newC = std::clamp(c, newA, MAX);
        newB = std::clamp(b, newA, newC);

        if (newA != a || newB != b || newC != c){
            a = newA;
            b = newB;
            c = newC;
            emit changed(a, b, c);
        }
        else emit updateForm();
    }

    void setB(int val){

        int newA = a;
        int newB = std::clamp(val,a,c);
        int newC = c;
        if (newA != a || newB !=b || newC !=c){
            a = newA;
            b= newB;
            c = newC;
            emit changed(a,b,c);
        }
        else emit updateForm();
    }
    void setC(int val){
        int newC, newA, newB;
        newC = std::clamp(val, MIN, MAX);
        newA = std::clamp(a, MIN, newC);
        newB = std::clamp(b, newA, newC);

        if (newA != a || newB != b || newC != c){
            a = newA;
            b = newB;
            c = newC;
            emit changed(a, b, c);
        }
        else emit updateForm();
    }
};

#endif // MODEL_H
