/*
author          Oliver Blaser
date            06.12.2026
copyright       MIT - Copyright (c) 2026 Oliver Blaser
*/

#include <cstdint>
#include <string>
#include <vector>

#include "catch2/catch.hpp"

#include <omw/utility.h>
#include <omw/version.h>



TEST_CASE("omw::MajMinVer ctor")
{
    omw::MajMinVer v;

    v = omw::MajMinVer();
    CHECK(v.major() == 0);
    CHECK(v.minor() == 0);
    CHECK(v.toString() == "0.0");

    v = omw::MajMinVer(1, 2);
    CHECK(v.major() == 1);
    CHECK(v.minor() == 2);
    CHECK(v.toString() == "1.2");

    v = omw::MajMinVer(-1, -2);
    CHECK(v.major() == -1);
    CHECK(v.minor() == -2);
    CHECK(v.toString() == "-1.-2");

    v = omw::MajMinVer(2, 4);
    CHECK(v.major() == 2);
    CHECK(v.minor() == 4);
    CHECK(v.toString() == "2.4");

    v = "5.9";
    CHECK(v.major() == 5);
    CHECK(v.minor() == 9);
    CHECK(v.toString() == "5.9");
}

TEST_CASE("omw::MajMinVer::set()")
{
    omw::MajMinVer v;

    v.set(1, 2);
    CHECK(v.major() == 1);
    CHECK(v.minor() == 2);
    CHECK(v.toString() == "1.2");

    v.set(-1, -2);
    CHECK(v.major() == -1);
    CHECK(v.minor() == -2);
    CHECK(v.toString() == "-1.-2");

    v.set(2, 4);
    CHECK(v.major() == 2);
    CHECK(v.minor() == 4);
    CHECK(v.toString() == "2.4");

    v.set("1.5");
    CHECK(v.major() == 1);
    CHECK(v.minor() == 5);
    CHECK(v.toString() == "1.5");
}

TEST_CASE("omw::MajMinVer::isValid()")
{
    omw::MajMinVer v;

    v = "2.3";
    CHECK(v.isValid());

    v = "-1.2";
    CHECK_FALSE(v.isValid());

    v = "1.-2";
    CHECK_FALSE(v.isValid());

    v = "1a.2";
    CHECK_FALSE(v.isValid());

    v = "1.a2";
    CHECK_FALSE(v.isValid());

    v = ".2";
    CHECK_FALSE(v.isValid());

    v = "1.";
    CHECK_FALSE(v.isValid());



    v = "1.2.3";
    CHECK_FALSE(v.isValid());

    v = "-1.2.3";
    CHECK_FALSE(v.isValid());

    v = "1.-2.3";
    CHECK_FALSE(v.isValid());

    v = "1.2.-3";
    CHECK_FALSE(v.isValid());

    v = "1a.2.3";
    CHECK_FALSE(v.isValid());

    v = "1.a2.3";
    CHECK_FALSE(v.isValid());

    v = "1.2.3y";
    CHECK_FALSE(v.isValid());

    v = ".2.3";
    CHECK_FALSE(v.isValid());

    v = "1..3";
    CHECK_FALSE(v.isValid());

    v = "1.2.";
    CHECK_FALSE(v.isValid());



    v = "1.2-beta.5";
    CHECK_FALSE(v.isValid());

    v = "1.2--beta.5";
    CHECK_FALSE(v.isValid());

    v = "1.2-beta.05";
    CHECK_FALSE(v.isValid());

    v = "1.2-beta.-5";
    CHECK_FALSE(v.isValid());

    v = "1.2-beta$.5";
    CHECK_FALSE(v.isValid());



    v = "1.2+00123.bld";
    CHECK_FALSE(v.isValid());

    v = "1.2+-00123.bld";
    CHECK_FALSE(v.isValid());

    v = "1.2+00123.bl@d";
    CHECK_FALSE(v.isValid());



    v = "1.2-beta.5+00123.bld";
    CHECK_FALSE(v.isValid());

    v = "1.2+00123.bld-beta.5";
    CHECK_FALSE(v.isValid());
}

TEST_CASE("omw::MajMinVer compare operators")
{
    const omw::MajMinVer v000(0, 0);
    const omw::MajMinVer v001(0, 1);
    const omw::MajMinVer v010(1, 0);
    const omw::MajMinVer v011(1, 1);
    const omw::MajMinVer v011_2(1, 1);

    CHECK_FALSE(v011 == v000);
    CHECK_FALSE(v011 == v001);
    CHECK_FALSE(v011 == v010);
    CHECK(v011 == v011_2);

    CHECK(v011 != v000);
    CHECK(v011 != v001);
    CHECK(v011 != v010);
    CHECK_FALSE(v011 != v011_2);

    CHECK_FALSE(v011 < v000);
    CHECK_FALSE(v011 < v001);
    CHECK_FALSE(v011 < v010);
    CHECK_FALSE(v011 < v011_2);

    CHECK_FALSE(v011 <= v000);
    CHECK_FALSE(v011 <= v001);
    CHECK_FALSE(v011 <= v010);
    CHECK(v011 <= v011_2);

    CHECK(v011 > v000);
    CHECK(v011 > v001);
    CHECK(v011 > v010);
    CHECK_FALSE(v011 > v011_2);

    CHECK(v011 >= v000);
    CHECK(v011 >= v001);
    CHECK(v011 >= v010);
    CHECK(v011 >= v011_2);
}



TEST_CASE("omw::Semver ctor")
{
    omw::Semver v;

    v = omw::Semver();
    CHECK(v.major() == 0);
    CHECK(v.minor() == 0);
    CHECK(v.patch() == 0);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "0.0.0");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == false);

    v = omw::Semver(1, 2, 3);
    CHECK(v.major() == 1);
    CHECK(v.minor() == 2);
    CHECK(v.patch() == 3);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "1.2.3");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == false);

    v = omw::Semver(-1, -2, -3);
    CHECK(v.major() == -1);
    CHECK(v.minor() == -2);
    CHECK(v.patch() == -3);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "-1.-2.-3");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == false);

    v = omw::Semver(2, 4, 8, "beta.3.a#b");
    CHECK(v.major() == 2);
    CHECK(v.minor() == 4);
    CHECK(v.patch() == 8);
    CHECK(v.preRelease() == "beta.3.a#b");
    REQUIRE(v.preReleaseIdentifiers().size() == 3);
    CHECK(v.preReleaseIdentifiers()[0] == "beta");
    CHECK(v.preReleaseIdentifiers()[1] == "3");
    CHECK(v.preReleaseIdentifiers()[2] == "a#b");
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "2.4.8-beta.3.a#b");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == true);

    v = omw::Semver(2, 4, 8, "", "000123.abcd$54987");
    CHECK(v.major() == 2);
    CHECK(v.minor() == 4);
    CHECK(v.patch() == 8);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "000123.abcd$54987");
    REQUIRE(v.buildIdentifiers().size() == 2);
    CHECK(v.buildIdentifiers()[0] == "000123");
    CHECK(v.buildIdentifiers()[1] == "abcd$54987");
    CHECK(v.toString() == "2.4.8+000123.abcd$54987");
    CHECK(v.hasBuild() == true);
    CHECK(v.isPreRelease() == false);

    v = "1.5.9";
    CHECK(v.major() == 1);
    CHECK(v.minor() == 5);
    CHECK(v.patch() == 9);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "1.5.9");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == false);

    v = "1.5.9-ab.%&(";
    CHECK(v.major() == 1);
    CHECK(v.minor() == 5);
    CHECK(v.patch() == 9);
    CHECK(v.preRelease() == "ab.%&(");
    REQUIRE(v.preReleaseIdentifiers().size() == 2);
    CHECK(v.preReleaseIdentifiers()[0] == "ab");
    CHECK(v.preReleaseIdentifiers()[1] == "%&(");
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "1.5.9-ab.%&(");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == true);

    v = "1.5.9+bld.00456$.asdf@";
    CHECK(v.major() == 1);
    CHECK(v.minor() == 5);
    CHECK(v.patch() == 9);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "bld.00456$.asdf@");
    REQUIRE(v.buildIdentifiers().size() == 3);
    CHECK(v.buildIdentifiers()[0] == "bld");
    CHECK(v.buildIdentifiers()[1] == "00456$");
    CHECK(v.buildIdentifiers()[2] == "asdf@");
    CHECK(v.toString() == "1.5.9+bld.00456$.asdf@");
    CHECK(v.hasBuild() == true);
    CHECK(v.isPreRelease() == false);

    v = "45.67.89-rc.5+00789";
    CHECK(v.major() == 45);
    CHECK(v.minor() == 67);
    CHECK(v.patch() == 89);
    CHECK(v.preRelease() == "rc.5");
    REQUIRE(v.preReleaseIdentifiers().size() == 2);
    CHECK(v.preReleaseIdentifiers()[0] == "rc");
    CHECK(v.preReleaseIdentifiers()[1] == "5");
    CHECK(v.build() == "00789");
    REQUIRE(v.buildIdentifiers().size() == 1);
    CHECK(v.buildIdentifiers()[0] == "00789");
    CHECK(v.toString() == "45.67.89-rc.5+00789");
    CHECK(v.hasBuild() == true);
    CHECK(v.isPreRelease() == true);
}

TEST_CASE("omw::Semver::set()")
{
    omw::Semver v;

    v.set(1, 2, 3);
    CHECK(v.major() == 1);
    CHECK(v.minor() == 2);
    CHECK(v.patch() == 3);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "1.2.3");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == false);

    v.set(-1, -2, -3);
    CHECK(v.major() == -1);
    CHECK(v.minor() == -2);
    CHECK(v.patch() == -3);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "-1.-2.-3");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == false);

    v.set(2, 4, 8, "beta.3.a#b");
    CHECK(v.major() == 2);
    CHECK(v.minor() == 4);
    CHECK(v.patch() == 8);
    CHECK(v.preRelease() == "beta.3.a#b");
    REQUIRE(v.preReleaseIdentifiers().size() == 3);
    CHECK(v.preReleaseIdentifiers()[0] == "beta");
    CHECK(v.preReleaseIdentifiers()[1] == "3");
    CHECK(v.preReleaseIdentifiers()[2] == "a#b");
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "2.4.8-beta.3.a#b");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == true);

    v.set(2, 4, 8, "", "000123.abcd$54987");
    CHECK(v.major() == 2);
    CHECK(v.minor() == 4);
    CHECK(v.patch() == 8);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "000123.abcd$54987");
    REQUIRE(v.buildIdentifiers().size() == 2);
    CHECK(v.buildIdentifiers()[0] == "000123");
    CHECK(v.buildIdentifiers()[1] == "abcd$54987");
    CHECK(v.toString() == "2.4.8+000123.abcd$54987");
    CHECK(v.hasBuild() == true);
    CHECK(v.isPreRelease() == false);

    v.set("1.5.9");
    CHECK(v.major() == 1);
    CHECK(v.minor() == 5);
    CHECK(v.patch() == 9);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "1.5.9");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == false);

    v.set("1.5.9-ab.%&(");
    CHECK(v.major() == 1);
    CHECK(v.minor() == 5);
    CHECK(v.patch() == 9);
    CHECK(v.preRelease() == "ab.%&(");
    REQUIRE(v.preReleaseIdentifiers().size() == 2);
    CHECK(v.preReleaseIdentifiers()[0] == "ab");
    CHECK(v.preReleaseIdentifiers()[1] == "%&(");
    CHECK(v.build() == "");
    CHECK(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "1.5.9-ab.%&(");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == true);

    v.set("1.5.9+bld.00456$.asdf@");
    CHECK(v.major() == 1);
    CHECK(v.minor() == 5);
    CHECK(v.patch() == 9);
    CHECK(v.preRelease() == "");
    CHECK(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "bld.00456$.asdf@");
    REQUIRE(v.buildIdentifiers().size() == 3);
    CHECK(v.buildIdentifiers()[0] == "bld");
    CHECK(v.buildIdentifiers()[1] == "00456$");
    CHECK(v.buildIdentifiers()[2] == "asdf@");
    CHECK(v.toString() == "1.5.9+bld.00456$.asdf@");
    CHECK(v.hasBuild() == true);
    CHECK(v.isPreRelease() == false);

    v.set("45.67.89-rc.5+00789.d.q");
    CHECK(v.major() == 45);
    CHECK(v.minor() == 67);
    CHECK(v.patch() == 89);
    CHECK(v.preRelease() == "rc.5");
    REQUIRE(v.preReleaseIdentifiers().size() == 2);
    CHECK(v.preReleaseIdentifiers()[0] == "rc");
    CHECK(v.preReleaseIdentifiers()[1] == "5");
    CHECK(v.build() == "00789.d.q");
    REQUIRE(v.buildIdentifiers().size() == 3);
    CHECK(v.buildIdentifiers()[0] == "00789");
    CHECK(v.buildIdentifiers()[1] == "d");
    CHECK(v.buildIdentifiers()[2] == "q");
    CHECK(v.toString() == "45.67.89-rc.5+00789.d.q");
    CHECK(v.hasBuild() == true);
    CHECK(v.isPreRelease() == true);
}

TEST_CASE("omw::Semver string array overloads")
{
    char pr0[] = "alpha.1";
    char pr1[] = "test";

    char* pr[] = { pr0, pr1 };
    const char* cpr[] = { "x", "3.a" };

    const char* const build[] = { "BUILD.IDENT", "test-x", "123" };

    omw::Semver v, v2;



    v = omw::Semver(1, 2, 3, pr, SIZEOF_ARRAY(pr), build, SIZEOF_ARRAY(build));
    v2.set(1, 2, 3, pr, SIZEOF_ARRAY(pr), build, SIZEOF_ARRAY(build));
    CHECK(v == v2);
    CHECK(v.major() == 1);
    CHECK(v.minor() == 2);
    CHECK(v.patch() == 3);
    CHECK(v.preRelease() == "alpha.1.test");
    REQUIRE(v.preReleaseIdentifiers().size() == 3);
    CHECK(v.preReleaseIdentifiers()[0] == "alpha");
    CHECK(v.preReleaseIdentifiers()[1] == "1");
    CHECK(v.preReleaseIdentifiers()[2] == "test");
    CHECK(v.build() == "BUILD.IDENT.test-x.123");
    REQUIRE(v.buildIdentifiers().size() == 4);
    CHECK(v.buildIdentifiers()[0] == "BUILD");
    CHECK(v.buildIdentifiers()[1] == "IDENT");
    CHECK(v.buildIdentifiers()[2] == "test-x");
    CHECK(v.buildIdentifiers()[3] == "123");
    CHECK(v.toString() == "1.2.3-alpha.1.test+BUILD.IDENT.test-x.123");
    CHECK(v.hasBuild() == true);
    CHECK(v.isPreRelease() == true);

    v = omw::Semver(1, 2, 3, cpr, SIZEOF_ARRAY(cpr), nullptr, 0);
    v2.set(1, 2, 3, cpr, SIZEOF_ARRAY(cpr), nullptr, 0);
    CHECK(v == v2);
    CHECK(v.major() == 1);
    CHECK(v.minor() == 2);
    CHECK(v.patch() == 3);
    CHECK(v.preRelease() == "x.3.a");
    REQUIRE(v.preReleaseIdentifiers().size() == 3);
    CHECK(v.preReleaseIdentifiers()[0] == "x");
    CHECK(v.preReleaseIdentifiers()[1] == "3");
    CHECK(v.preReleaseIdentifiers()[2] == "a");
    CHECK(v.build() == "");
    REQUIRE(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "1.2.3-x.3.a");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == true);



    cpr[0] = "beta";

    v = omw::Semver(1, 2, 3, nullptr, 0, cpr, SIZEOF_ARRAY(cpr));
    v2.set(1, 2, 3, nullptr, 0, cpr, SIZEOF_ARRAY(cpr));
    CHECK(v == v2);
    CHECK(v.major() == 1);
    CHECK(v.minor() == 2);
    CHECK(v.patch() == 3);
    CHECK(v.preRelease() == "");
    REQUIRE(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "beta.3.a");
    REQUIRE(v.buildIdentifiers().size() == 3);
    REQUIRE(v.buildIdentifiers()[0] == "beta");
    REQUIRE(v.buildIdentifiers()[1] == "3");
    REQUIRE(v.buildIdentifiers()[2] == "a");
    CHECK(v.toString() == "1.2.3+beta.3.a");
    CHECK(v.hasBuild() == true);
    CHECK(v.isPreRelease() == false);



    const char* oneEmpty[] = { "" };
    const char* twoEmpty[] = { "", "" };

    v = omw::Semver(1, 2, 3, oneEmpty, SIZEOF_ARRAY(oneEmpty), twoEmpty, SIZEOF_ARRAY(twoEmpty));
    v2.set(1, 2, 3, oneEmpty, SIZEOF_ARRAY(oneEmpty), twoEmpty, SIZEOF_ARRAY(twoEmpty));
    CHECK(v == v2);
    CHECK(v.major() == 1);
    CHECK(v.minor() == 2);
    CHECK(v.patch() == 3);
    CHECK(v.preRelease() == "");
    REQUIRE(v.preReleaseIdentifiers().size() == 0);
    CHECK(v.build() == "");
    REQUIRE(v.buildIdentifiers().size() == 0);
    CHECK(v.toString() == "1.2.3");
    CHECK(v.hasBuild() == false);
    CHECK(v.isPreRelease() == false);
}

TEST_CASE("omw::Semver::isValid()")
{
    omw::Semver v;

    v = "1.2.3";
    CHECK(v.isValid());

    v = "-1.2.3";
    CHECK_FALSE(v.isValid());

    v = "1.-2.3";
    CHECK_FALSE(v.isValid());

    v = "1.2.-3";
    CHECK_FALSE(v.isValid());

    v = "1a.2.3";
    CHECK_FALSE(v.isValid());

    v = "1.a2.3";
    CHECK_FALSE(v.isValid());

    v = "1.2.3y";
    CHECK_FALSE(v.isValid());

    v = ".2.3";
    CHECK_FALSE(v.isValid());

    v = "1..3";
    CHECK_FALSE(v.isValid());

    v = "1.2.";
    CHECK_FALSE(v.isValid());



    v = "1.2.3-beta.5";
    CHECK(v.isValid());

    v = "1.2.3--beta.5";
    CHECK(v.isValid());

    v = "1.2.3-beta.05";
    CHECK_FALSE(v.isValid());

    v = "1.2.3-beta.-5";
    CHECK(v.isValid());

    v = "1.2.3-beta$.5";
    CHECK_FALSE(v.isValid());



    v = "1.2.3+00123.bld";
    CHECK(v.isValid());

    v = "1.2.3+-00123.bld";
    CHECK(v.isValid());

    v = "1.2.3+00123.bl@d";
    CHECK_FALSE(v.isValid());



    v = "1.2.3-beta.5+00123.bld";
    CHECK(v.isValid());

    v = "1.2.3+00123.bld-beta.5";
    CHECK(v.isValid());
}

TEST_CASE("omw::Semver compare operators")
{
    const omw::Semver v000(0, 0, 0, "5");
    const omw::Semver v001(0, 0, 1, "1");
    const omw::Semver v010(0, 1, 0, "beta");
    const omw::Semver v011(0, 1, 1, "0");
    const omw::Semver v011_2(0, 1, 1, "0");
    const omw::Semver v100(1, 0, 0, "alpha");
    const omw::Semver v101(1, 0, 1, "12");
    const omw::Semver v110(1, 1, 0, "rc.1");
    const omw::Semver v111(1, 1, 1, "rc");

    CHECK_FALSE(v011 == v000);
    CHECK_FALSE(v011 == v001);
    CHECK_FALSE(v011 == v010);
    CHECK(v011 == v011_2);
    CHECK_FALSE(v011 == v100);
    CHECK_FALSE(v011 == v101);
    CHECK_FALSE(v011 == v110);
    CHECK_FALSE(v011 == v111);

    CHECK(v011 != v000);
    CHECK(v011 != v001);
    CHECK(v011 != v010);
    CHECK_FALSE(v011 != v011_2);
    CHECK(v011 != v100);
    CHECK(v011 != v101);
    CHECK(v011 != v110);
    CHECK(v011 != v111);

    CHECK_FALSE(v011 < v000);
    CHECK_FALSE(v011 < v001);
    CHECK_FALSE(v011 < v010);
    CHECK_FALSE(v011 < v011_2);
    CHECK(v011 < v100);
    CHECK(v011 < v101);
    CHECK(v011 < v110);
    CHECK(v011 < v111);

    CHECK_FALSE(v011 <= v000);
    CHECK_FALSE(v011 <= v001);
    CHECK_FALSE(v011 <= v010);
    CHECK(v011 <= v011_2);
    CHECK(v011 <= v100);
    CHECK(v011 <= v101);
    CHECK(v011 <= v110);
    CHECK(v011 <= v111);

    CHECK(v011 > v000);
    CHECK(v011 > v001);
    CHECK(v011 > v010);
    CHECK_FALSE(v011 > v011_2);
    CHECK_FALSE(v011 > v100);
    CHECK_FALSE(v011 > v101);
    CHECK_FALSE(v011 > v110);
    CHECK_FALSE(v011 > v111);

    CHECK(v011 >= v000);
    CHECK(v011 >= v001);
    CHECK(v011 >= v010);
    CHECK(v011 >= v011_2);
    CHECK_FALSE(v011 >= v100);
    CHECK_FALSE(v011 >= v101);
    CHECK_FALSE(v011 >= v110);
    CHECK_FALSE(v011 >= v111);
}

TEST_CASE("omw::Semver compare operators pre-release")
{
    const omw::Semver v00(1, 2, 3, "alpha");
    const omw::Semver v01(1, 2, 3, "alpha.1");
    const omw::Semver v02(1, 2, 3, "aplha.test");
    const omw::Semver v03(1, 2, 3, "beta");
    const omw::Semver v04(1, 2, 3, "beta.3");
    const omw::Semver v05(1, 2, 3, "beta.10");
    const omw::Semver v06(1, 2, 3, "beta.10abc");
    const omw::Semver v07(1, 2, 3, "beta.3abc");
    const omw::Semver v08(1, 2, 3, "rc");
    const omw::Semver vMax(1, 2, 3);
    omw::Semver v;

    v = v00;
    CHECK(((v == v00) && !(v == v01) && !(v == v02) && !(v == v03) && !(v == v04) && !(v == v05) && !(v == v06) && !(v == v07) && !(v == v08) && !(v == vMax)));
    CHECK((!(v != v00) && (v != v01) && (v != v02) && (v != v03) && (v != v04) && (v != v05) && (v != v06) && (v != v07) && (v != v08) && (v != vMax)));
    CHECK((!(v < v00) && (v < v01) && (v < v02) && (v < v03) && (v < v04) && (v < v05) && (v < v06) && (v < v07) && (v < v08) && (v < vMax)));
    CHECK((!(v > v00) && !(v > v01) && !(v > v02) && !(v > v03) && !(v > v04) && !(v > v05) && !(v > v06) && !(v > v07) && !(v > v08) && !(v > vMax)));
    CHECK(((v <= v00) && (v <= v01) && (v <= v02) && (v <= v03) && (v <= v04) && (v <= v05) && (v <= v06) && (v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && !(v >= v01) && !(v >= v02) && !(v >= v03) && !(v >= v04) && !(v >= v05) && !(v >= v06) && !(v >= v07) && !(v >= v08) && !(v >= vMax)));

    v = v01;
    CHECK((!(v == v00) && (v == v01) && !(v == v02) && !(v == v03) && !(v == v04) && !(v == v05) && !(v == v06) && !(v == v07) && !(v == v08) && !(v == vMax)));
    CHECK(((v != v00) && !(v != v01) && (v != v02) && (v != v03) && (v != v04) && (v != v05) && (v != v06) && (v != v07) && (v != v08) && (v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && (v < v02) && (v < v03) && (v < v04) && (v < v05) && (v < v06) && (v < v07) && (v < v08) && (v < vMax)));
    CHECK(((v > v00) && !(v > v01) && !(v > v02) && !(v > v03) && !(v > v04) && !(v > v05) && !(v > v06) && !(v > v07) && !(v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && (v <= v01) && (v <= v02) && (v <= v03) && (v <= v04) && (v <= v05) && (v <= v06) && (v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && !(v >= v02) && !(v >= v03) && !(v >= v04) && !(v >= v05) && !(v >= v06) && !(v >= v07) && !(v >= v08) && !(v >= vMax)));

    v = v02;
    CHECK((!(v == v00) && !(v == v01) && (v == v02) && !(v == v03) && !(v == v04) && !(v == v05) && !(v == v06) && !(v == v07) && !(v == v08) && !(v == vMax)));
    CHECK(((v != v00) && (v != v01) && !(v != v02) && (v != v03) && (v != v04) && (v != v05) && (v != v06) && (v != v07) && (v != v08) && (v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && !(v < v02) && (v < v03) && (v < v04) && (v < v05) && (v < v06) && (v < v07) && (v < v08) && (v < vMax)));
    CHECK(((v > v00) && (v > v01) && !(v > v02) && !(v > v03) && !(v > v04) && !(v > v05) && !(v > v06) && !(v > v07) && !(v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && !(v <= v01) && (v <= v02) && (v <= v03) && (v <= v04) && (v <= v05) && (v <= v06) && (v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && (v >= v02) && !(v >= v03) && !(v >= v04) && !(v >= v05) && !(v >= v06) && !(v >= v07) && !(v >= v08) && !(v >= vMax)));

    v = v03;
    CHECK((!(v == v00) && !(v == v01) && !(v == v02) && (v == v03) && !(v == v04) && !(v == v05) && !(v == v06) && !(v == v07) && !(v == v08) && !(v == vMax)));
    CHECK(((v != v00) && (v != v01) && (v != v02) && !(v != v03) && (v != v04) && (v != v05) && (v != v06) && (v != v07) && (v != v08) && (v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && !(v < v02) && !(v < v03) && (v < v04) && (v < v05) && (v < v06) && (v < v07) && (v < v08) && (v < vMax)));
    CHECK(((v > v00) && (v > v01) && (v > v02) && !(v > v03) && !(v > v04) && !(v > v05) && !(v > v06) && !(v > v07) && !(v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && !(v <= v01) && !(v <= v02) && (v <= v03) && (v <= v04) && (v <= v05) && (v <= v06) && (v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && (v >= v02) && (v >= v03) && !(v >= v04) && !(v >= v05) && !(v >= v06) && !(v >= v07) && !(v >= v08) && !(v >= vMax)));

    v = v04;
    CHECK((!(v == v00) && !(v == v01) && !(v == v02) && !(v == v03) && (v == v04) && !(v == v05) && !(v == v06) && !(v == v07) && !(v == v08) && !(v == vMax)));
    CHECK(((v != v00) && (v != v01) && (v != v02) && (v != v03) && !(v != v04) && (v != v05) && (v != v06) && (v != v07) && (v != v08) && (v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && !(v < v02) && !(v < v03) && !(v < v04) && (v < v05) && (v < v06) && (v < v07) && (v < v08) && (v < vMax)));
    CHECK(((v > v00) && (v > v01) && (v > v02) && (v > v03) && !(v > v04) && !(v > v05) && !(v > v06) && !(v > v07) && !(v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && !(v <= v01) && !(v <= v02) && !(v <= v03) && (v <= v04) && (v <= v05) && (v <= v06) && (v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && (v >= v02) && (v >= v03) && (v >= v04) && !(v >= v05) && !(v >= v06) && !(v >= v07) && !(v >= v08) && !(v >= vMax)));

    v = v05;
    CHECK((!(v == v00) && !(v == v01) && !(v == v02) && !(v == v03) && !(v == v04) && (v == v05) && !(v == v06) && !(v == v07) && !(v == v08) && !(v == vMax)));
    CHECK(((v != v00) && (v != v01) && (v != v02) && (v != v03) && (v != v04) && !(v != v05) && (v != v06) && (v != v07) && (v != v08) && (v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && !(v < v02) && !(v < v03) && !(v < v04) && !(v < v05) && (v < v06) && (v < v07) && (v < v08) && (v < vMax)));
    CHECK(((v > v00) && (v > v01) && (v > v02) && (v > v03) && (v > v04) && !(v > v05) && !(v > v06) && !(v > v07) && !(v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && !(v <= v01) && !(v <= v02) && !(v <= v03) && !(v <= v04) && (v <= v05) && (v <= v06) && (v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && (v >= v02) && (v >= v03) && (v >= v04) && (v >= v05) && !(v >= v06) && !(v >= v07) && !(v >= v08) && !(v >= vMax)));

    v = v06;
    CHECK((!(v == v00) && !(v == v01) && !(v == v02) && !(v == v03) && !(v == v04) && !(v == v05) && (v == v06) && !(v == v07) && !(v == v08) && !(v == vMax)));
    CHECK(((v != v00) && (v != v01) && (v != v02) && (v != v03) && (v != v04) && (v != v05) && !(v != v06) && (v != v07) && (v != v08) && (v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && !(v < v02) && !(v < v03) && !(v < v04) && !(v < v05) && !(v < v06) && (v < v07) && (v < v08) && (v < vMax)));
    CHECK(((v > v00) && (v > v01) && (v > v02) && (v > v03) && (v > v04) && (v > v05) && !(v > v06) && !(v > v07) && !(v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && !(v <= v01) && !(v <= v02) && !(v <= v03) && !(v <= v04) && !(v <= v05) && (v <= v06) && (v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && (v >= v02) && (v >= v03) && (v >= v04) && (v >= v05) && (v >= v06) && !(v >= v07) && !(v >= v08) && !(v >= vMax)));

    v = v07;
    CHECK((!(v == v00) && !(v == v01) && !(v == v02) && !(v == v03) && !(v == v04) && !(v == v05) && !(v == v06) && (v == v07) && !(v == v08) && !(v == vMax)));
    CHECK(((v != v00) && (v != v01) && (v != v02) && (v != v03) && (v != v04) && (v != v05) && (v != v06) && !(v != v07) && (v != v08) && (v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && !(v < v02) && !(v < v03) && !(v < v04) && !(v < v05) && !(v < v06) && !(v < v07) && (v < v08) && (v < vMax)));
    CHECK(((v > v00) && (v > v01) && (v > v02) && (v > v03) && (v > v04) && (v > v05) && (v > v06) && !(v > v07) && !(v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && !(v <= v01) && !(v <= v02) && !(v <= v03) && !(v <= v04) && !(v <= v05) && !(v <= v06) && (v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && (v >= v02) && (v >= v03) && (v >= v04) && (v >= v05) && (v >= v06) && (v >= v07) && !(v >= v08) && !(v >= vMax)));

    v = v08;
    CHECK((!(v == v00) && !(v == v01) && !(v == v02) && !(v == v03) && !(v == v04) && !(v == v05) && !(v == v06) && !(v == v07) && (v == v08) && !(v == vMax)));
    CHECK(((v != v00) && (v != v01) && (v != v02) && (v != v03) && (v != v04) && (v != v05) && (v != v06) && (v != v07) && !(v != v08) && (v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && !(v < v02) && !(v < v03) && !(v < v04) && !(v < v05) && !(v < v06) && !(v < v07) && !(v < v08) && (v < vMax)));
    CHECK(((v > v00) && (v > v01) && (v > v02) && (v > v03) && (v > v04) && (v > v05) && (v > v06) && (v > v07) && !(v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && !(v <= v01) && !(v <= v02) && !(v <= v03) && !(v <= v04) && !(v <= v05) && !(v <= v06) && !(v <= v07) && (v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && (v >= v02) && (v >= v03) && (v >= v04) && (v >= v05) && (v >= v06) && (v >= v07) && (v >= v08) && !(v >= vMax)));

    v = vMax;
    CHECK((!(v == v00) && !(v == v01) && !(v == v02) && !(v == v03) && !(v == v04) && !(v == v05) && !(v == v06) && !(v == v07) && !(v == v08) && (v == vMax)));
    CHECK(((v != v00) && (v != v01) && (v != v02) && (v != v03) && (v != v04) && (v != v05) && (v != v06) && (v != v07) && (v != v08) && !(v != vMax)));
    CHECK((!(v < v00) && !(v < v01) && !(v < v02) && !(v < v03) && !(v < v04) && !(v < v05) && !(v < v06) && !(v < v07) && !(v < v08) && !(v < vMax)));
    CHECK(((v > v00) && (v > v01) && (v > v02) && (v > v03) && (v > v04) && (v > v05) && (v > v06) && (v > v07) && (v > v08) && !(v > vMax)));
    CHECK((!(v <= v00) && !(v <= v01) && !(v <= v02) && !(v <= v03) && !(v <= v04) && !(v <= v05) && !(v <= v06) && !(v <= v07) && !(v <= v08) && (v <= vMax)));
    CHECK(((v >= v00) && (v >= v01) && (v >= v02) && (v >= v03) && (v >= v04) && (v >= v05) && (v >= v06) && (v >= v07) && (v >= v08) && (v >= vMax)));
}
