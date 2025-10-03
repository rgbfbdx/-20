#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Shape {
public:
    virtual void Show() = 0;
    virtual void Save(ofstream& f) = 0;
    virtual void Load(ifstream& f) = 0;
    virtual ~Shape() {}
};

class Square : public Shape {
    int x, y, a;
public:
    Square(int _x=0, int _y=0, int _a=0) { x=_x; y=_y; a=_a; }
    void Show() { cout << "Square x="<<x<<" y="<<y<<" a="<<a<<endl; }
    void Save(ofstream& f) { f << "S " << x << " " << y << " " << a << endl; }
    void Load(ifstream& f) { f >> x >> y >> a; }
};

class Rectangle : public Shape {
    int x, y, w, h;
public:
    Rectangle(int _x=0,int _y=0,int _w=0,int _h=0){x=_x;y=_y;w=_w;h=_h;}
    void Show() { cout<<"Rectangle x="<<x<<" y="<<y<<" w="<<w<<" h="<<h<<endl; }
    void Save(ofstream& f) { f << "R " << x << " " << y << " " << w << " " << h << endl; }
    void Load(ifstream& f) { f >> x >> y >> w >> h; }
};

class Circle : public Shape {
    int x, y, r;
public:
    Circle(int _x=0,int _y=0,int _r=0){x=_x;y=_y;r=_r;}
    void Show(){cout<<"Circle x="<<x<<" y="<<y<<" r="<<r<<endl;}
    void Save(ofstream& f){f<<"C "<<x<<" "<<y<<" "<<r<<endl;}
    void Load(ifstream& f){f>>x>>y>>r;}
};

int main() {
    vector<Shape*> arr;
    arr.push_back(new Square(1,2,5));
    arr.push_back(new Rectangle(0,0,3,6));
    arr.push_back(new Circle(5,5,10));

    ofstream fout("shapes.txt");
    for(auto s:arr) s->Save(fout);
    fout.close();

    for(auto s:arr) delete s;
    arr.clear();

    ifstream fin("shapes.txt");
    vector<Shape*> arr2;
    char t;
    while(fin>>t){
        Shape* s=0;
        if(t=='S') s=new Square();
        else if(t=='R') s=new Rectangle();
        else if(t=='C') s=new Circle();
        if(s){ s->Load(fin); arr2.push_back(s);}
    }
    fin.close();

    for(auto s:arr2) s->Show();

    for(auto s:arr2) delete s;
}
