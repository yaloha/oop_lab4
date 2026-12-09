#include <gtest/gtest.h>

#include <memory>
#include <sstream>
#include <stdexcept>
#include <numbers>

#include "cone.h"
#include "cube.h"
#include "solid.h"
#include "solid_set.h"
#include "sphere.h"

namespace {

constexpr double Pi = std::numbers::pi;
constexpr double Eps = 1e-6;

}

TEST(SolidTest, SphereVolume) {
    Sphere s(2.0);
    EXPECT_NEAR(s.volume(), 4.0 / 3.0 * Pi * 8.0, Eps);
}

TEST(SolidTest, CubeVolume) {
    Cube c(2.0);
    EXPECT_NEAR(c.volume(), 8.0, Eps);
}

TEST(SolidTest, ConeVolume) {
    Cone c(2.0, 4.0);
    EXPECT_NEAR(c.volume(), Pi * 4.0 * 4.0 / 3.0, Eps);
}

TEST(SolidTest, SphereRadius) {
    EXPECT_DOUBLE_EQ(Sphere(2.5).radius(), 2.5);
}

TEST(SolidTest, CubeSide) {
    EXPECT_DOUBLE_EQ(Cube(1.5).side(), 1.5);
}

TEST(SolidTest, ConeSlantHeight) {
    EXPECT_NEAR(Cone(3.0, 4.0).slant_height(), 5.0, Eps);
}

TEST(SolidTest, PrintWorks) {
    std::ostringstream os;
    os << Cone(3.0, 4.0);
    const std::string out = os.str();
    EXPECT_NE(out.find("Cone: r = 3 h = 4"), std::string::npos);
}

TEST(SolidTest, ReadWorks) {
    std::istringstream is("2");
    Sphere s;
    is >> s;
    EXPECT_NEAR(s.volume(), 4.0 / 3.0 * Pi * 8.0, Eps);
}

TEST(SolidTest, ReadNegativeBlocked) {
    std::istringstream is("-5");
    Sphere s;
    EXPECT_THROW(is >> s, std::invalid_argument);
}

TEST(SolidTest, ReadBadInputBlocked) {
    std::istringstream is("abc");
    Cone c;
    EXPECT_THROW(is >> c, std::invalid_argument);
}

TEST(SolidTest, ConstrRejectsNegative) {
    EXPECT_THROW(Sphere(-1.0), std::invalid_argument);
    EXPECT_THROW(Cube(-1.0), std::invalid_argument);
    EXPECT_THROW(Cone(-1.0, 2.0), std::invalid_argument);
}

TEST(SolidTest, EqualityByMetrics) {
    Sphere s(1.0);
    Cone c(1.0, 4.0);
    EXPECT_TRUE(s == c);
}

TEST(SolidTest, InequalityForDiffMetrics) {
    EXPECT_FALSE(Sphere(1.0) == Sphere(2.0));
    EXPECT_TRUE(Cone(1.0, 1.0) != Cone(1.0, 2.0));
}

TEST(SolidTest, DoubleReturnsMetric) {
    Sphere s(2.0);
    const double value = static_cast<double>(s);
    EXPECT_NEAR(value, s.volume(), Eps);
}

TEST(SolidTest, DynamicCastCorrectType) {
    std::unique_ptr<Solid> s = std::make_unique<Cone>(3.0, 4.0);

    Cone* cone = dynamic_cast<Cone*>(s.get());
    ASSERT_NE(cone, nullptr);
    EXPECT_NEAR(cone->slant_height(), 5.0, Eps);
}

TEST(SolidTest, DynamicCastWrongType) {
    std::unique_ptr<Solid> s = std::make_unique<Sphere>(2.0);
    EXPECT_EQ(dynamic_cast<Cube*>(s.get()), nullptr);
    EXPECT_EQ(dynamic_cast<Cone*>(s.get()), nullptr);
}

TEST(SolidSetTest, EmptySet) {
    SolidSet set;
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.size(), 0u);
    EXPECT_NEAR(set.total_volume(), 0.0, Eps);
}

TEST(SolidSetTest, TotalVolume) {
    SolidSet set;
    set.add(new Sphere(1.0));
    set.add(new Cube(2.0));
    set += new Cone(3.0, 4.0);

    const double v = 4.0 / 3.0 * Pi + 8.0 + 12.0 * Pi;
    EXPECT_NEAR(set.total_volume(), v, Eps);
    EXPECT_EQ(set.size(), 3u);
}

TEST(SolidSetTest, PrintContainsAllClasses) {
    SolidSet set;
    set.add(new Sphere(1.0));
    set.add(new Cube(1.0));
    set.add(new Cone(1.0, 1.0));

    std::ostringstream os;
    os << set;
    const std::string out = os.str();
    EXPECT_NE(out.find("Sphere"), std::string::npos);
    EXPECT_NE(out.find("Cube"), std::string::npos);
    EXPECT_NE(out.find("Cone"), std::string::npos);
}

TEST(SolidSetTest, OutOfRangeError) {
    SolidSet set;
    set.add(new Cube(1.0));
    EXPECT_NO_THROW(set[0]);
    EXPECT_THROW(set[1], std::out_of_range);
}

TEST(SolidSetTest, DeepCopyTest) {
    SolidSet a;
    a.add(new Cube(2.0));

    SolidSet b(a);
    EXPECT_EQ(b.size(), 1u);
    EXPECT_NEAR(b.total_volume(), a.total_volume(), Eps);
    EXPECT_NE(&a[0], &b[0]);
}

