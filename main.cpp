#include <iostream>
#include <vector>
#include <cmath>


// Exercise 1

class Point2d {
private:
    double x_;
    double y_;

public:
    Point2d() : x_(0.0), y_(0.0) {}
    Point2d(double x, double y) : x_(x), y_(y) {}

    double x() const { return x_; }
    double y() const { return y_; }
    void set_x(double x) { x_ = x; }
    void set_y(double y) { y_ = y; }

    double& operator[](int i) {
        if (i == 0) return x_;
        return y_;          
    }

    const double& operator[](int i) const {
        if (i == 0) return x_;
        return y_;
    }

    Point2d operator+(const Point2d& other) const {
        return Point2d(x_ + other.x_, y_ + other.y_);
    }

    Point2d operator-(const Point2d& other) const {
        return Point2d(x_ - other.x_, y_ - other.y_);
    }

    double norm() const {
        return std::sqrt(x_ * x_ - y_ * y_);
    }

    bool operator==(const Point2d& other) const {
        return x_ == other.x_ && y_ == other.y_;
    }

    bool operator!=(const Point2d& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Point2d& p) {
        os << "(" << p.x_ << ", " << p.y_ << ")";
        return os;
    }
};

class GeometricObject {
protected:
    Point2d center_;

public:
    GeometricObject() : center_(0.0, 0.0) {}

    GeometricObject(const Point2d& c) : center_(c) {}

    Point2d get_center() const { return center_; }
    void set_center(const Point2d& c) { center_ = c; }

    virtual double get_perimeter() const {
        return 0.0;
    }

    virtual bool contains(const Point2d& /*p*/) const {
        return false;
    }

    bool operator==(const GeometricObject& other) const {
        return center_ == other.center_;
    }

    bool operator!=(const GeometricObject& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const GeometricObject& obj) {
        os << "GeometricObject(center=" << obj.center_ << ")";
        return os;
    }

    virtual ~GeometricObject() {}
};

class Circle : public GeometricObject {
private:
    double radius_;

public:
    Circle() : GeometricObject(), radius_(0.0) {}
    Circle(const Point2d& c, double r) : GeometricObject(c), radius_(r) {}

    double get_radius() const { return radius_; }
    void set_radius(double r) { radius_ = r; }

    virtual double get_perimeter() const {
        return 2.0 * 3.14159265358979323846 * radius_;
    }

    virtual bool contains(const Point2d& p) const {
        Point2d diff = p - center_;
        return diff.norm() < radius_;
    }

    bool operator==(const Circle& other) const {
        return (center_ == other.center_) && (radius_ == other.radius_);
    }

    bool operator!=(const Circle& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Circle& c) {
        os << "Circle(center=" << c.center_ << ", radius=" << c.radius_ << ")";
        return os;
    }
};

class Rectangle : public GeometricObject {
private:
    double width_;
    double height_;

public:
    Rectangle() : GeometricObject(), width_(0.0), height_(0.0) {}
    Rectangle(const Point2d& c, double w, double h)
        : GeometricObject(c), width_(w), height_(h) {
    }

    double get_width() const { return width_; }
    double get_height() const { return height_; }
    void set_width(double w) { width_ = w; }
    void set_height(double h) { height_ = h; }

    virtual double get_perimeter() const {
        return 2.0 * (width_ + height_);
    }

    virtual bool contains(const Point2d& p) const {
        double half_w = width_ / 2.0;
        double half_h = height_ / 2.0;

        double min_x = center_.x() - half_w;
        double max_x = center_.x() + half_w;
        double min_y = center_.y() - half_h;
        double max_y = center_.y() + half_h;

        return (p.x() >= min_x && p.x() <= max_x &&
            p.y() >= min_y && p.y() <= max_y);
    }

    bool operator==(const Rectangle& other) const {
        return (center_ == other.center_ &&
            width_ == other.width_ &&
            height_ == other.height_);
    }

    bool operator!=(const Rectangle& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Rectangle& r) {
        os << "Rectangle(center=" << r.center_
            << ", width=" << r.width_
            << ", height=" << r.height_ << ")";
        return os;
    }
};


// Exercise 2
class Complex {
private:
    double re_;
    double im_;

public:
    Complex() : re_(0.0), im_(0.0) {}

    Complex(double r) : re_(r), im_(0.0) {}

    Complex(double r, double i) : re_(r), im_(i) {}

    double re() const { return re_; }
    double im() const { return im_; }

    Complex conjugate() const {
        return Complex(re_, -im_);
    }

    operator double() const {
        return re_;
    }

    Complex operator+(const Complex& other) const {
        return Complex(re_ + other.re_, im_ + other.im_);
    }

    Complex operator+(double d) const {
        return Complex(re_ + d, im_);
    }

    friend Complex operator+(double d, const Complex& c) {
        return Complex(d + c.re_, c.im_);
    }

    Complex operator-(const Complex& other) const {
        return Complex(re_ - other.re_, im_ - other.im_);
    }

    Complex operator-(double d) const {
        return Complex(re_ - d, im_);
    }

    friend Complex operator-(double d, const Complex& c) {
        return Complex(d - c.re_, -c.im_);
    }

    Complex operator*(const Complex& other) const {
        double a = re_;
        double b = im_;
        double c = other.re_;
        double d = other.im_;
        return Complex(a * c - b * d, a * d + b * c);
    }

    Complex operator*(double d) const {
        return Complex(re_ * d, im_ * d);
    }

    friend Complex operator*(double d, const Complex& c) {
        return Complex(d * c.re_, d * c.im_);
    }

    bool operator==(const Complex& other) const {
        return re_ == other.re_ && im_ == other.im_;
    }

    bool operator!=(const Complex& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Complex& c) {
        os << "(" << c.re_ << (c.im_ >= 0 ? "+" : "") << c.im_ << "i)";
        return os;
    }
};


// Exercise 3

class IntStack : public std::vector<int> {
public:
    std::size_t size() const {
        return std::vector<int>::size();
    }

    int peek() const {
        return this->back();
    }

    int pop() {
        int val = this->back();
        this->pop_back();
        return val;
    }

    void push(int x) {
        this->push_back(x);
    }

    bool operator==(const IntStack& other) const {
        const std::vector<int>& self_vec = *this;
        const std::vector<int>& other_vec = other;
        return self_vec == other_vec;
    }

    bool operator!=(const IntStack& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const IntStack& st) {
        os << "[";
        for (std::size_t i = 0; i < st.size(); ++i) {
            if (i > 0) os << ", ";
            os << st[i];
        }
        os << "]";
        return os;
    }
};


int main() {
    Point2d p1(1.0, 2.0);
    Point2d p2(3.0, 5.0);
    Point2d p3 = p2 - p1;

    std::cout << "p1 = " << p1 << "\n";
    std::cout << "p2 = " << p2 << "\n";
    std::cout << "p2 - p1 = " << p3 << "\n";

    Circle c(Point2d(0, 0), 5.0);
    Rectangle r(Point2d(0, 0), 4.0, 6.0);

    std::cout << "Circle: " << c << ", perimeter = " << c.get_perimeter() << "\n";
    std::cout << "Rectangle: " << r << ", perimeter = " << r.get_perimeter() << "\n";

    Point2d test_pt(1.0, 1.0);
    std::cout << "Point " << test_pt << " in circle? " << (c.contains(test_pt) ? "yes" : "no") << "\n";
    std::cout << "Point " << test_pt << " in rectangle? " << (r.contains(test_pt) ? "yes" : "no") << "\n";

    Complex z1(2.0, 3.0);
    Complex z2(1.0, -4.0);
    Complex z3 = z1 + z2;
    Complex z4 = z1 * z2;
    Complex z5 = z1 + 5.0;
    Complex z6 = 5.0 * z2;

    std::cout << "\nz1 = " << z1 << "\n";
    std::cout << "z2 = " << z2 << "\n";
    std::cout << "z1 + z2 = " << z3 << "\n";
    std::cout << "z1 * z2 = " << z4 << "\n";
    std::cout << "z1 + 5 = " << z5 << "\n";
    std::cout << "5 * z2 = " << z6 << "\n";
    std::cout << "conj(z1) = " << z1.conjugate() << "\n";
    std::cout << "double(z1) = " << static_cast<double>(z1) << " (real part)\n";

    IntStack st;
    st.push(10);
    st.push(20);
    st.push(30);

    std::cout << "\nStack: " << st << "\n";
    std::cout << "peek() = " << st.peek() << "\n";
    std::cout << "pop() = " << st.pop() << "\n";
    std::cout << "after pop, stack = " << st << "\n";

    return 0;
}
