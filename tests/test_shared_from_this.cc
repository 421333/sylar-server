#include <iostream>
#include <memory>
using namespace std;

class C {
public:
  C(int b = 10) : a(b) { cout << "construct" << endl; }
  ~C() { cout << "destruct" << endl; }
  void show() const { cout << "a = " << a << endl; }
  C *object_ptr() { return this; }

private:
  int a;
};

/*
当一个类被share_ptr管理，且在类的成员函数里需要把当前类对象作为参数传给其他函数时，就需要传递一个指向自身的share_ptr。
通俗点，一个类中，可能会定义某些方法会返回当前对象的this指针，但是呢，我们由不想直接去操作管理该裸指针的生命周期，太麻烦，还容易出错，
我们想着是不是可以用智能指针去管理呢，所以就写下这样的错误代码：
*/ 
int main(){
    shared_ptr<C> p1(new C(999));
    cout<<p1.use_count()<<endl;
    // shared_ptr<C> p2(p1->object_ptr())这里发生了什么？
    // 1.p1->object_ptr()返回了C*，p1的引用计数为1
    // 2.shared_ptr<C> p2(p1->object_ptr())将C*转换为shared_ptr<C>，p2的引用计数为1
    shared_ptr<C> p2(p1->object_ptr());
    cout<<p2.use_count()<<endl;

    /*
    construct
    1
    1
    destruct
    destruct
    free(): double free detected in tcache 2
    已中止 (核心已转储)
    */ 

    /*
    原因很简单，我们将对象的this指针返回回去，this是一个普通指针，交给p2管理，p2根本感知不到这个裸指针被其他智能指针p1已经引用管理起来了，
    所以此时，p1和p2实际上是引用了同一个对象内存，但是他们内部的引用计数都是1，所以出作用域会调用两次析构函数，导致double free.
    */ 

    /*
    解决：
    C++11引入shared_from_this，使用方式如下：继承enable_shared_from_this，调用shared_from_this()去返回this指针的share_ptr。
    重写object_ptr：
    shared_ptr<C> object_ptr(){
        return shared_from_this();
    }
    程序输出：
    construct
    1
    2
    destruct
    */ 
    return 0;
}
