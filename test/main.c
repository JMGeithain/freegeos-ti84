/* Pruefstand fuer Ti84 1.9.2: uebersetzt den Rechenkern
 * (Ti84/tlogic.goc, als eine Uebersetzungseinheit
 * eingebunden, damit auch die static-Interna pruefbar
 * bleiben) mit gcc und prueft Mathematik, Parser,
 * komplexe Zahlen, Listen, Statistik/Regression, Matrizen,
 * Verteilungen, Graphen-CALC, TVM, Einheiten, Periodensystem,
 * TI-Basic-Teilmenge und die Tasten-Geometrie bei kleiner und
 * grosser Fensterflaeche.
 *   gcc -Wall -Wextra -o harness main.c -lm && ./harness
 * Rueckgabe 0 = alles gut, sonst Zahl der Fehler. */
#include <stdio.h>
#include <string.h>
#include <math.h>

typedef unsigned short word;
typedef unsigned char byte;
typedef short sword;
typedef long sdword;
typedef unsigned long dword;
typedef int Boolean;
#define TRUE 1
#define FALSE 0

#include "../Ti84/tsoft.goh"
#include "../Ti84/tlogic.goc"

static int fails, checks;

#define CHECK(cond, msg) do { \
    checks++; \
    if (!(cond)) { printf("FEHLER: %s (Zeile %d)\n", msg, __LINE__); fails++; } \
} while (0)

#define NEAR(a, b, tol, msg) CHECK(fabs((a) - (b)) < (tol), msg)

/* Ausdruck auswerten und reellen Wert liefern. */
static double
Ev(const char *expr)
{
    Val v;
    int e = EvalExpr(expr, 0, 0, &v);
    if (e) {
        printf("  (Fehler %s bei %s)\n", ErrText(e), expr);
        return 1e300;
    }
    return v.c.re;
}

static int
EvErr(const char *expr)
{
    Val v;
    return EvalExpr(expr, 0, 0, &v);
}

int main(void)
{
    char out[80];
    double x, y;
    int i, r;

    CalcReset();

    /* --- Grundrechen und Vorrang --- */
    NEAR(Ev("2+3*4"), 14, 1e-12, "Vorrang Punkt vor Strich");
    NEAR(Ev("(2+3)*4"), 20, 1e-12, "Klammern");
    NEAR(Ev("2^3^2"), 512, 1e-9, "Potenz rechtsassoziativ");
    NEAR(Ev("-2^2"), -4, 1e-12, "Negation schwaecher als Potenz");
    NEAR(Ev("(-2)^2"), 4, 1e-12, "(-2)^2");
    NEAR(Ev("10/4"), 2.5, 1e-12, "Division");
    NEAR(Ev("1.5E3"), 1500, 1e-9, "EE-Schreibweise E");
    NEAR(Ev("1.5EE-2"), 0.015, 1e-12, "EE-Schreibweise EE");
    NEAR(Ev("50%"), 0.5, 1e-12, "Prozent");
    NEAR(Ev("5!"), 120, 1e-9, "Fakultaet");
    NEAR(Ev("0.5!"), 0.8862269255, 1e-9, "Gamma(1.5)");
    /* Implizite Multiplikation */
    NEAR(Ev("2pi"), 2 * M_PI, 1e-12, "2pi implizit");
    NEAR(Ev("3(4+1)"), 15, 1e-12, "3(4+1) implizit");
    NEAR(Ev("(1+2)(3+4)"), 21, 1e-12, "Klammer mal Klammer");
    tiVariables['X' - 'A'].re = 3;
    NEAR(Ev("2X"), 6, 1e-12, "2X implizit");
    NEAR(Ev("2X^2"), 18, 1e-12, "2X^2");
    tiVariables['A' - 'A'].re = 2;
    tiVariables['B' - 'A'].re = 5;
    NEAR(Ev("AB"), 10, 1e-12, "AB implizit");
    NEAR(Ev("3sin(pi/2)"), 3, 1e-12, "3sin implizit");

    /* --- Trigonometrie, DEG/RAD --- */
    NEAR(Ev("sin(pi/6)"), 0.5, 1e-12, "sin RAD");
    NEAR(Ev("cos(pi)"), -1, 1e-12, "cos pi");
    NEAR(Ev("tan(pi/4)"), 1, 1e-12, "tan pi/4");
    NEAR(Ev("asin(0.5)"), M_PI / 6, 1e-12, "asin RAD");
    NEAR(Ev("acos(0.5)"), M_PI / 3, 1e-12, "acos RAD");
    NEAR(Ev("atan(1)"), M_PI / 4, 1e-12, "atan RAD");
    tiDegreeMode = 1;
    NEAR(Ev("sin(30)"), 0.5, 1e-12, "sin DEG");
    NEAR(Ev("cos(60)"), 0.5, 1e-12, "cos DEG");
    NEAR(Ev("asin(0.5)"), 30, 1e-10, "asin DEG");
    NEAR(Ev("atan(1)"), 45, 1e-10, "atan DEG");
    tiDegreeMode = 0;
    for (i = -20; i <= 20; i++) {
        NEAR(dsin(i * 0.37), sin(i * 0.37), 1e-12, "dsin gegen libm");
        NEAR(dcos(i * 0.53), cos(i * 0.53), 1e-12, "dcos gegen libm");
        NEAR(datan(i * 0.41), atan(i * 0.41), 1e-12, "datan gegen libm");
    }
    /* --- exp/ln/log/Wurzeln --- */
    NEAR(Ev("ln(e)"), 1, 1e-12, "ln e");
    NEAR(Ev("log(1000)"), 3, 1e-12, "log 1000");
    NEAR(Ev("log(8,2)"), 3, 1e-12, "log Basis 2");
    NEAR(Ev("logBASE(8,2)"), 3, 1e-12, "logBASE");
    NEAR(Ev("sqrt(2)"), sqrt(2), 1e-14, "sqrt 2");
    NEAR(Ev("cbrt(27)"), 3, 1e-12, "cbrt 27");
    NEAR(Ev("cbrt(-8)"), -2, 1e-12, "cbrt -8");
    NEAR(Ev("2^(1/3)"), cbrt(2), 1e-12, "xRoot");
    for (i = 1; i <= 20; i++) {
        NEAR(dln(i * 1.7), log(i * 1.7), 1e-12, "dln gegen libm");
        NEAR(dexp(i * 0.31 - 3), exp(i * 0.31 - 3), 1e-10, "dexp gegen libm");
        NEAR(dsqrt(i * 3.3), sqrt(i * 3.3), 1e-12, "dsqrt gegen libm");
        NEAR(dpow(i * 0.7, 2.5), pow(i * 0.7, 2.5), 1e-9, "dpow gegen libm");
    }
    NEAR(Ev("sinh(1)"), sinh(1), 1e-12, "sinh");
    NEAR(Ev("cosh(1)"), cosh(1), 1e-12, "cosh");
    NEAR(Ev("tanh(1)"), tanh(1), 1e-12, "tanh");
    NEAR(Ev("asinh(sinh(2))"), 2, 1e-12, "asinh Umkehr");
    NEAR(Ev("acosh(cosh(2))"), 2, 1e-12, "acosh Umkehr");
    NEAR(Ev("atanh(tanh(0.5))"), 0.5, 1e-12, "atanh Umkehr");

    /* --- NUM-Funktionen --- */
    NEAR(Ev("abs(-3)"), 3, 1e-12, "abs");
    NEAR(Ev("int(-1.5)"), -2, 1e-12, "int rundet ab");
    NEAR(Ev("iPart(-1.5)"), -1, 1e-12, "iPart");
    NEAR(Ev("fPart(-1.5)"), -0.5, 1e-12, "fPart");
    NEAR(Ev("round(3.14159,2)"), 3.14, 1e-12, "round 2 Stellen");
    NEAR(Ev("round(1234,-2)"), 1200, 1e-9, "round negativ");
    NEAR(Ev("min(3,7)"), 3, 1e-12, "min");
    NEAR(Ev("max(3,7)"), 7, 1e-12, "max");
    NEAR(Ev("gcd(12,18)"), 6, 1e-12, "gcd");
    NEAR(Ev("lcm(4,6)"), 12, 1e-12, "lcm");
    NEAR(Ev("mod(17,5)"), 2, 1e-12, "mod");

    /* --- Kombinatorik und Zufall --- */
    NEAR(Ev("5nCr2"), 10, 1e-9, "nCr Infix");
    NEAR(Ev("5nPr2"), 20, 1e-9, "nPr Infix");
    NEAR(Ev("10nCr3"), 120, 1e-9, "10 ueber 3");
    NEAR(dncr(52, 5), 2598960, 1e-3, "52 ueber 5");
    for (i = 0; i < 100; i++) {
        double v = drand();
        CHECK(v >= 0 && v < 1, "rand in [0,1)");
    }
    for (i = 0; i < 50; i++) {
        double v = Ev("randInt(1,6)");
        CHECK(v >= 1 && v <= 6 && v == floor(v), "randInt Wuerfel");
    }

    /* --- Vergleich und Logik --- */
    NEAR(Ev("3=3"), 1, 1e-12, "Gleichheit");
    NEAR(Ev("3!=3"), 0, 1e-12, "Ungleichheit");
    NEAR(Ev("2<3"), 1, 1e-12, "kleiner");
    NEAR(Ev("2>=3"), 0, 1e-12, "groesser gleich");
    NEAR(Ev("1 and 0"), 0, 1e-12, "and");
    NEAR(Ev("1 or 0"), 1, 1e-12, "or");
    NEAR(Ev("1 xor 1"), 0, 1e-12, "xor");
    NEAR(Ev("not(0)"), 1, 1e-12, "not");

    /* --- Komplexe Zahlen --- */
    tiComplexMode = 1;
    r = EvalStatement("(1+2i)*(3+4i)", out, 80);
    CHECK(r == 0 && strcmp(out, "-5+10i") == 0, "komplex multiplizieren");
    r = EvalStatement("1/i", out, 80);
    CHECK(r == 0 && strcmp(out, "-i") == 0, "1/i = -i");
    NEAR(Ev("abs(3+4i)"), 5, 1e-12, "abs komplex");
    NEAR(Ev("real(3+4i)"), 3, 1e-12, "real");
    NEAR(Ev("imag(3+4i)"), 4, 1e-12, "imag");
    r = EvalStatement("conj(3+4i)", out, 80);
    CHECK(strcmp(out, "3-4i") == 0, "conj");
    NEAR(Ev("angle(1+i)"), M_PI / 4, 1e-12, "angle RAD");
    r = EvalStatement("sqrt(-4)", out, 80);
    CHECK(strcmp(out, "2i") == 0, "sqrt(-4) komplex");
    r = EvalStatement("(-8)^(1/3)", out, 80);
    CHECK(r == 0, "negative Basis gebrochener Exponent komplex");
    tiComplexMode = 0;
    CHECK(EvErr("sqrt(-4)") == ERR_DOMAIN, "sqrt(-4) Real DOMAIN");
    CHECK(EvErr("1/0") == ERR_DIVZERO, "Division durch 0");
    CHECK(EvErr("ln(0)") == ERR_DOMAIN, "ln 0 DOMAIN");
    CHECK(EvErr("asin(2)") == ERR_DOMAIN, "asin 2 DOMAIN");
    CHECK(EvErr("2+") == ERR_SYNTAX, "Syntaxfehler");
    CHECK(EvErr("200!") == ERR_OVERFLOW, "Fakultaet Overflow");
    CHECK(EvErr("") == ERR_SYNTAX, "leer Syntax");

    /* --- Variablen, STO, Ans, Formatierung --- */
    CalcReset();
    r = EvalStatement("5->A", out, 80);
    CHECK(r == 0 && tiVariables[0].re == 5, "STO Variable");
    NEAR(Ev("A^2"), 25, 1e-12, "Variable lesen");
    NEAR(Ev("Ans"), 5, 1e-12, "Ans");
    r = EvalStatement("1/3>Frac", out, 80);
    CHECK(strcmp(out, "1/3") == 0, ">Frac");
    r = EvalStatement("0.75>Frac", out, 80);
    CHECK(strcmp(out, "3/4") == 0, ">Frac 0.75");
    r = EvalStatement("3.5>DMS", out, 80);
    CHECK(strstr(out, "3d30'") != 0, ">DMS");
    FmtNum(12345678901.0, out);
    CHECK(strstr(out, "E10") != 0, "Sci bei grossen Zahlen");
    tiFixDecimals = 2;
    FmtNum(3.14159, out);
    CHECK(strcmp(out, "3.14") == 0, "Fix 2");
    FmtNum(3.0, out);
    CHECK(strcmp(out, "3.00") == 0, "Fix 2 Nullen");
    tiFixDecimals = -1;
    tiSciNotation = 1;
    FmtNum(12345.0, out);
    CHECK(strstr(out, "1.2345E4") != 0, "Sci-Modus");
    tiSciNotation = 2;
    FmtNum(12345.0, out);
    CHECK(strstr(out, "12.345E3") != 0, "Eng-Modus");
    tiSciNotation = 0;
    FmtNum(0.0000123, out);
    CHECK(strstr(out, "E-5") != 0, "kleine Zahl Sci");
    FmtNum(-0.5, out);
    CHECK(strcmp(out, "-0.5") == 0, "negative Zahl Format");

    /* --- Listen --- */
    CalcReset();
    r = EvalStatement("{1,2,3,4}->L1", out, 80);
    CHECK(r == 1 && tiListLengths[0] == 4, "Liste speichern");
    NEAR(Ev("L1(3)"), 3, 1e-12, "Listenelement");
    NEAR(Ev("mean(L1)"), 2.5, 1e-12, "mean Liste");
    NEAR(Ev("median(L1)"), 2.5, 1e-12, "median Liste");
    NEAR(Ev("sum(L1)"), 10, 1e-12, "sum Liste");
    NEAR(Ev("prod(L1)"), 24, 1e-12, "prod Liste");
    NEAR(Ev("stdDev(L1)"), 1.290994449, 1e-9, "stdDev Liste");
    NEAR(Ev("min(L1)"), 1, 1e-12, "min Liste");
    NEAR(Ev("max(L1)"), 4, 1e-12, "max Liste");
    NEAR(Ev("dim(L1)"), 4, 1e-12, "dim Liste");
    r = EvalStatement("L1+10", out, 80);
    CHECK(r == 1 && strstr(out, "11") != 0, "Liste plus Skalar");
    r = EvalStatement("cumSum(L1)", out, 80);
    CHECK(strstr(out, "10") != 0, "cumSum");
    r = EvalStatement("deltaList(L1)", out, 80);
    CHECK(r == 1, "deltaList");
    r = EvalStatement("seq(X^2,X,1,4)", out, 80);
    CHECK(r == 1 && strstr(out, "16") != 0, "seq Quadrate");
    NEAR(Ev("sum(seq(X,X,1,12))"), 78, 1e-9, "sum seq Gauss");
    r = EvalStatement("SortD({3,1,2})", out, 80);
    CHECK(strstr(out, "{3 2 1}") != 0, "SortD");

    /* --- Statistik und Regression --- */
    CalcReset();
    EvalStatement("{1,2,3,4,5}->L1", out, 80);
    EvalStatement("{2,4,5,4,6}->L2", out, 80);
    {
        double mean, sx, sigma, n, sum, sumsq, q1, med, q3;
        CHECK(ListStats(0, &mean, &sx, &sigma, &n, &sum, &sumsq),
              "ListStats laeuft");
        NEAR(mean, 3, 1e-12, "1-Var mean");
        NEAR(sx, 1.58113883, 1e-8, "1-Var Sx");
        NEAR(sigma, 1.41421356, 1e-8, "1-Var sigma");
        ListQuartiles(0, &q1, &med, &q3);
        NEAR(med, 3, 1e-12, "Median Quartile");
        NEAR(q1, 1.5, 1e-12, "Q1");
        NEAR(q3, 4.5, 1e-12, "Q3");
    }
    CHECK(LinReg(0, 1), "LinReg laeuft");
    NEAR(tiRegressionA, 0.8, 1e-12, "LinReg a");
    NEAR(tiRegressionB, 1.8, 1e-12, "LinReg b");
    NEAR(tiRegressionR, 0.852802865, 1e-8, "LinReg r");
    EvalStatement("{1,2,3,4}->L1", out, 80);
    EvalStatement("{1,4,9,16}->L2", out, 80);
    CHECK(QuadReg(0, 1), "QuadReg laeuft");
    NEAR(tiRegressionA, 1, 1e-9, "QuadReg a=1");
    NEAR(tiRegressionB, 0, 1e-9, "QuadReg b=0");
    NEAR(tiRegressionR, 1, 1e-9, "QuadReg R2=1");
    EvalStatement("{1,2,3}->L1", out, 80);
    EvalStatement("{2,4,8}->L2", out, 80);
    CHECK(TransReg(0, 1, 0), "ExpReg laeuft");
    NEAR(tiRegressionA, 1, 1e-9, "ExpReg a=1");
    NEAR(tiRegressionB, 2, 1e-9, "ExpReg b=2");
    EvalStatement("{1,2,4}->L1", out, 80);
    EvalStatement("{1,4,16}->L2", out, 80);
    CHECK(TransReg(0, 1, 1), "PwrReg laeuft");
    NEAR(tiRegressionB, 2, 1e-9, "PwrReg Exponent 2");

    /* --- Matrizen --- */
    CalcReset();
    tiMatrices[0][0][0] = 1; tiMatrices[0][0][1] = 2;
    tiMatrices[0][1][0] = 3; tiMatrices[0][1][1] = 4;
    tiMatrices[1][0][0] = 5; tiMatrices[1][0][1] = 6;
    tiMatrices[1][1][0] = 7; tiMatrices[1][1][1] = 8;
    NEAR(Ev("det([A])"), -2, 1e-12, "det [A]");
    NEAR(Ev("[A](2,1)"), 3, 1e-12, "Matrix-Element");
    r = EvalStatement("[A]+[B]", out, 80);
    CHECK(r == 2 && tiResultMatrix[0][0] == 6 && tiResultMatrix[1][1] == 12,
          "Matrix Addition");
    r = EvalStatement("[A]*[B]", out, 80);
    CHECK(r == 2 && tiResultMatrix[0][0] == 19 && tiResultMatrix[1][1] == 50,
          "Matrix Multiplikation");
    r = EvalStatement("[A]^-1", out, 80);
    CHECK(r == 2, "Matrix Inverse laeuft");
    NEAR(tiResultMatrix[0][0], -2, 1e-12, "Inverse [0][0]");
    NEAR(tiResultMatrix[0][1], 1, 1e-12, "Inverse [0][1]");
    NEAR(tiResultMatrix[1][0], 1.5, 1e-12, "Inverse [1][0]");
    NEAR(tiResultMatrix[1][1], -0.5, 1e-12, "Inverse [1][1]");
    r = EvalStatement("[A]^T", out, 80);
    CHECK(r == 2 && tiResultMatrix[0][1] == 3, "Transponierte");
    r = EvalStatement("rref([A])", out, 80);
    CHECK(r == 2 && fabs(tiResultMatrix[0][0] - 1) < 1e-12
          && fabs(tiResultMatrix[1][1] - 1) < 1e-12
          && fabs(tiResultMatrix[0][1]) < 1e-12, "rref Einheitsmatrix");
    r = EvalStatement("2*[A]", out, 80);
    CHECK(r == 2 && tiResultMatrix[1][1] == 8, "Skalar mal Matrix");

    /* --- Verteilungen (Tabellenwerte) --- */
    NEAR(Ev("normalcdf(-1,1)"), 0.682689492, 5e-7, "normalcdf +-1");
    NEAR(Ev("normalcdf(-2,2)"), 0.954499736, 5e-7, "normalcdf +-2");
    NEAR(Ev("normalpdf(0)"), 0.398942280, 1e-9, "normalpdf 0");
    NEAR(Ev("invNorm(0.975)"), 1.959963985, 5e-6, "invNorm 0.975");
    NEAR(Ev("invNorm(0.5)"), 0, 1e-7, "invNorm 0.5");
    NEAR(tCdf1(0, 10), 0.5, 1e-12, "tcdf 0");
    NEAR(tCdf1(2.228, 10), 0.975, 1e-4, "tcdf Tabellenwert");
    NEAR(chi2Cdf1(3.841, 1), 0.95, 1e-4, "chi2 Tabellenwert");
    NEAR(chi2Cdf1(18.307, 10), 0.95, 1e-4, "chi2 df10");
    NEAR(Ev("binompdf(10,0.5,5)"), 0.24609375, 1e-12, "binompdf");
    NEAR(Ev("binomcdf(10,0.5,5)"), 0.623046875, 1e-12, "binomcdf");
    NEAR(Ev("poissonpdf(3,2)"), 0.224041808, 1e-9, "poissonpdf");
    NEAR(Ev("poissoncdf(3,2)"), 0.423190081, 1e-9, "poissoncdf");
    NEAR(Ev("tcdf(-1,1,10)"), 0.659107, 1e-5, "tcdf Intervall");

    /* --- Graphen-CALC --- */
    CalcReset();
    scopy(tiYFunctions[0], "X^2-4", EXPRMAX);
    scopy(tiYFunctions[1], "X+2", EXPRMAX);
    CHECK(GraphZero(0, 1, &x), "GraphZero findet");
    NEAR(x, 2, 1e-9, "GraphZero x=2");
    CHECK(GraphZero(0, -5, &x), "GraphZero links");
    NEAR(x, -2, 1e-9, "GraphZero x=-2");
    CHECK(GraphExtremum(0, 0, &x, &y), "Minimum findet");
    NEAR(x, 0, 1e-6, "Minimum x=0");
    NEAR(y, -4, 1e-9, "Minimum y=-4");
    scopy(tiYFunctions[0], "-X^2+9", EXPRMAX);
    CHECK(GraphExtremum(0, 1, &x, &y), "Maximum findet");
    NEAR(y, 9, 1e-9, "Maximum y=9");
    scopy(tiYFunctions[0], "X^2", EXPRMAX);
    scopy(tiYFunctions[1], "2X+3", EXPRMAX);
    CHECK(GraphIntersect(0, 1, 2, &x, &y), "Intersect findet");
    NEAR(x, 3, 1e-9, "Intersect x=3");
    NEAR(y, 9, 1e-9, "Intersect y=9");
    NEAR(GraphDeriv(0, 3), 6, 1e-6, "dy/dx von X^2 bei 3");
    NEAR(GraphIntegral(0, 0, 3), 9, 1e-9, "Integral X^2 0..3");
    NEAR(Ev("nDeriv(X^3,X,2)"), 12, 1e-6, "nDeriv");
    NEAR(Ev("fnInt(X^2,X,0,3)"), 9, 1e-9, "fnInt");
    NEAR(Ev("fMin(X^2-4X,X,0,10)"), 2, 1e-6, "fMin");
    NEAR(Ev("fMax(-X^2+6X,X,0,10)"), 3, 1e-6, "fMax");
    NEAR(Ev("solve(X^2-9,X,0,10)"), 3, 1e-9, "solve");
    NEAR(EvalYAt(0, 4), 16, 1e-12, "Y1(4)");
    NEAR(Ev("Y1(5)"), 25, 1e-12, "Y1 als Funktion");

    /* --- Winkel-Umrechnungen --- */
    NEAR(Ev("R>Pr(3,4)"), 5, 1e-12, "R>Pr");
    tiDegreeMode = 1;
    NEAR(Ev("R>Ptheta(1,1)"), 45, 1e-10, "R>Ptheta DEG");
    NEAR(Ev("P>Rx(2,60)"), 1, 1e-12, "P>Rx DEG");
    NEAR(Ev("P>Ry(2,30)"), 1, 1e-12, "P>Ry DEG");
    tiDegreeMode = 0;

    /* --- TVM --- */
    tiTvmValues[0] = 360; tiTvmValues[1] = 6; tiTvmValues[2] = 200000;
    tiTvmValues[3] = 0; tiTvmValues[4] = 0;
    /* Achtung: I% ist hier der Periodenzins; 6% Jahreszins
     * waeren 0.5% je Monat. Test mit Monatszins 0.5: */
    tiTvmValues[1] = 0.5;
    CHECK(TvmSolve(3), "TVM PMT loesen");
    NEAR(tiTvmValues[3], -1199.101, 0.01, "TVM Rate Hauskredit");
    CHECK(TvmSolve(4), "TVM FV loesen");
    NEAR(tiTvmValues[4], 0, 0.01, "TVM FV wieder 0");
    tiTvmValues[4] = 10000; tiTvmValues[2] = 0; tiTvmValues[3] = -100;
    tiTvmValues[1] = 0;
    CHECK(TvmSolve(0), "TVM N loesen");
    NEAR(tiTvmValues[0], 100, 1e-6, "TVM N=100 ohne Zins");

    /* --- Einheiten und Periodensystem --- */
    NEAR(UnitConvert(0, 2, 3, 1000), 1, 1e-12, "m nach km");
    NEAR(UnitConvert(0, 4, 2, 1), 0.0254, 1e-12, "in nach m");
    NEAR(UnitConvert(4, 1, 0, 36), 10, 1e-12, "km/h nach m/s");
    NEAR(TempConvert(0, 1, 100), 212, 1e-12, "C nach F");
    NEAR(TempConvert(1, 0, 32), 0, 1e-12, "F nach C");
    NEAR(TempConvert(0, 2, 0), 273.15, 1e-12, "C nach K");
    CHECK(strcmp(elementSymbols[25], "Fe") == 0, "Element 26 Eisen");
    CHECK(strcmp(elementSymbols[0], "H") == 0, "Element 1 Wasserstoff");
    CHECK(strcmp(elementSymbols[117], "Og") == 0, "Element 118 Oganesson");
    NEAR(elementMasses[25], 55.845, 1e-12, "Atommasse Eisen");

    /* --- TI-Basic-Teilmenge --- */
    CalcReset();
    scopy(tiPrograms[0][0], "Disp \"HALLO\"", 64);
    scopy(tiPrograms[0][1], "0->S", 64);
    scopy(tiPrograms[0][2], "For(I,1,5)", 64);
    scopy(tiPrograms[0][3], "S+I->S", 64);
    scopy(tiPrograms[0][4], "End", 64);
    scopy(tiPrograms[0][5], "Disp S", 64);
    r = RunProgram(0);
    CHECK(r == 0, "Programm laeuft");
    CHECK(programOutputCount >= 2 && strcmp(programOutput[0], "HALLO") == 0,
          "Disp Text");
    CHECK(strcmp(programOutput[1], "15") == 0, "For-Schleife Summe 15");
    /* If/Then/Else */
    for (i = 0; i < PROGLINES; i++) tiPrograms[1][i][0] = 0;
    scopy(tiPrograms[1][0], "5->A", 64);
    scopy(tiPrograms[1][1], "If A>3", 64);
    scopy(tiPrograms[1][2], "Then", 64);
    scopy(tiPrograms[1][3], "Disp \"GROSS\"", 64);
    scopy(tiPrograms[1][4], "Else", 64);
    scopy(tiPrograms[1][5], "Disp \"KLEIN\"", 64);
    scopy(tiPrograms[1][6], "End", 64);
    r = RunProgram(1);
    CHECK(r == 0 && programOutputCount == 1
          && strcmp(programOutput[0], "GROSS") == 0, "If Then Else");
    /* While und Goto */
    for (i = 0; i < PROGLINES; i++) tiPrograms[2][i][0] = 0;
    scopy(tiPrograms[2][0], "1->I", 64);
    scopy(tiPrograms[2][1], "Lbl A", 64);
    scopy(tiPrograms[2][2], "I*2->I", 64);
    scopy(tiPrograms[2][3], "If I<10", 64);
    scopy(tiPrograms[2][4], "Goto A", 64);
    scopy(tiPrograms[2][5], "Disp I", 64);
    r = RunProgram(2);
    CHECK(r == 0 && strcmp(programOutput[0], "16") == 0, "Lbl/Goto");

    /* --- Tastenlayout und Geometrie --- */
    CHECK(NKEYS == 50, "50 Tasten wie Original");
    CHECK(strcmp(tiKeys[K_YEQ].main, "Y=") == 0, "Y= Taste");
    CHECK(strcmp(tiKeys[K_YEQ].second, "STAT PLOT") == 0,
          "2nd Y= STAT PLOT");
    CHECK(strcmp(tiKeys[K_MODE].second, "QUIT") == 0, "2nd MODE QUIT");
    CHECK(strcmp(tiKeys[K_DEL].second, "INS") == 0, "2nd DEL INS");
    CHECK(strcmp(tiKeys[K_GRAPH].second, "TABLE") == 0,
          "2nd GRAPH TABLE");
    CHECK(strcmp(tiKeys[K_MATH].alpha, "A") == 0, "ALPHA MATH = A");
    CHECK(strcmp(tiKeys[K_STO].alpha, "X") == 0, "ALPHA STO = X");
    CHECK(strcmp(tiKeys[K_ENTER].second, "ENTRY") == 0,
          "2nd ENTER ENTRY");
    CHECK(strcmp(tiKeys[K_ON].second, "OFF") == 0, "2nd ON OFF");
    CHECK(strcmp(tiKeys[K_0].second, "CATALOG") == 0,
          "2nd 0 CATALOG");
    {
        static const sword sizes[4][2] = {
            { 380, 560 }, { 800, 560 }, { 300, 440 }, { 1024, 768 }
        };
        int si;
        for (si = 0; si < 4; si++) {
            sword bl, bt, br, bb, l, t, rr, b;
            BodyRect(sizes[si][0], sizes[si][1], &bl, &bt, &br, &bb);
            CHECK(br - bl > 150 && bb - bt > 300,
                  "Gehaeuse hat sinnvolle Groesse");
            CHECK(bl >= 0 && br <= sizes[si][0]
                  && bt >= 0 && bb <= sizes[si][1],
                  "Gehaeuse im Fenster");
            /* Jede Taste ist treffbar und liegt im Gehaeuse */
            for (i = 0; i < NKEYS; i++) {
                KeyRect(i, bl, bt, br, bb, &l, &t, &rr, &b);
                CHECK(rr > l + 8 && b > t + 4, "Taste gross genug");
                CHECK(l >= bl && rr <= br && b <= bb,
                      "Taste im Gehaeuse");
                CHECK(KeyAt((l + rr) / 2, (t + b) / 2,
                            bl, bt, br, bb) == i,
                      "Taste trifft sich selbst");
            }
            LcdRect(bl, bt, br, bb, &l, &t, &rr, &b);
            CHECK(rr > l + 100 && b > t + 50, "Display gross genug");
        }
    }
    /* Schriftgroessen der Systemschriften */
    CHECK(SnapFontSize(FONTROLE_TEXT, 11) == 10
          || SnapFontSize(FONTROLE_TEXT, 11) == 12,
          "Berkeley Groesse gerundet");
    CHECK(SnapFontSize(FONTROLE_NUMBER, 10) == 9
          || SnapFontSize(FONTROLE_NUMBER, 10) == 12,
          "Bison Groesse gerundet");
    CHECK(SnapFontSize(FONTROLE_TITLE, 20) == 18
          || SnapFontSize(FONTROLE_TITLE, 20) == 24,
          "University Groesse gerundet");

    /* --- Teil-Aktualisierung 1.1 (Schwarz-Fehler) ---
     * Regression: In 1.0 baute jede Eingabe die ganze Szene
     * neu auf (Johannes: "erst mal alles schwarz"). Die
     * Entscheidung in TiDirtyFlags muss fuer Tippen nur die
     * Eingabezeile, fuer 2nd/ALPHA nur Status+Taste, fuer
     * TRACE nur die Ueberlagerung und fuer ENTER Display+
     * Verlauf verlangen - nie die ganze Flaeche. */
    {
        TiCacheState cache, now;
        TiRect rc;
        int flags;
        /* Home-Screen, nichts geaendert ausser Eingabe */
        cache.screen = now.screen = 0;
        cache.err = now.err = 0;
        cache.off = now.off = 0;
        cache.histN = now.histN = 3;
        cache.mod = now.mod = 0;
        cache.home = now.home = 1;
        cache.graph = now.graph = 0;
        flags = TiDirtyFlags(&cache, &now, 0);
        CHECK(flags == TI_DIRTY_EDITLINE,
              "Tippen nur Eingabezeile");
        /* 2nd umschalten: Display + Taste, kein Vollfenster */
        now.mod = 1;
        flags = TiDirtyFlags(&cache, &now, 0);
        CHECK(flags == (TI_DIRTY_LCD | TI_DIRTY_KEYS),
              "2nd malt Display+Taste (Status sichtbar, 1.2)");
        now.mod = 0;
        /* ENTER: Verlauf waechst -> Display + Verlaufstafel */
        now.histN = 4;
        flags = TiDirtyFlags(&cache, &now, 0);
        CHECK(flags == (TI_DIRTY_LCD | TI_DIRTY_HIST),
              "ENTER Display+Verlauf");
        now.histN = 3;
        /* Bildschirmwechsel (Menue/Y=/GRAPH): nur Display */
        now.screen = 5; now.home = 0;
        flags = TiDirtyFlags(&cache, &now, 0);
        CHECK(flags == TI_DIRTY_LCD, "Screenwechsel nur Display");
        /* Fehleranzeige und OFF: nur Display */
        cache.screen = 5; cache.home = 0;
        now.err = 1;
        CHECK(TiDirtyFlags(&cache, &now, 0) == TI_DIRTY_LCD,
              "Fehler nur Display");
        now.err = 0; now.off = 1;
        CHECK(TiDirtyFlags(&cache, &now, 0) == TI_DIRTY_LCD,
              "OFF nur Display");
        now.off = 0;
        /* Display bleibt aus (Maus loslassen nach 2nd+ON):
         * nur Taste, keine Eingabezeile ins dunkle Display */
        cache.off = now.off = 1;
        cache.home = now.home = 1;
        CHECK(TiDirtyFlags(&cache, &now, 0) == TI_DIRTY_KEYS,
              "OFF bleibt aus nur Taste");
        cache.off = now.off = 0;
        /* Fehleranzeige bleibt, Pfeil wechselt Quit/Goto:
         * Display neu, keine Eingabezeile darueber */
        cache.err = now.err = 1;
        CHECK(TiDirtyFlags(&cache, &now, 0) == TI_DIRTY_LCD,
              "Fehlerauswahl nur Display");
        cache.err = now.err = 0;
        cache.home = now.home = 0;
        /* Menue-Pfeil: Display (Liste), nicht mehr */
        CHECK(TiDirtyFlags(&cache, &now, 0) == TI_DIRTY_LCD,
              "Menue nur Display");
        /* TRACE bewegen bei sauberem Graph-Cache: nur Kreuz */
        cache.graph = now.graph = 1;
        CHECK(TiDirtyFlags(&cache, &now, 1) == TI_DIRTY_TRACE,
              "TRACE nur Fadenkreuz");
        /* Graph-Cache veraltet: Display neu, aber nur Display */
        CHECK(TiDirtyFlags(&cache, &now, 0) == TI_DIRTY_LCD,
              "Graph neu nur Display");
        /* 2nd auf dem Graphen: nur die Taste (Ring) */
        now.mod = 1;
        CHECK(TiDirtyFlags(&cache, &now, 1) == TI_DIRTY_KEYS,
              "2nd im Graphen nur Taste");
        now.mod = 0;
        /* Ausschnitt-Groessen: Eingabezeile ist ein Bruchteil
         * der Fensterflaeche, klein wie maximiert. */
        TiEditLineRect(380, 560, 15, &rc);
        CHECK(TiRectPermille(&rc, 380, 560) < 40,
              "Eingabezeile klein < 4 Prozent");
        TiEditLineRect(1280, 1024, 21, &rc);
        CHECK(TiRectPermille(&rc, 1280, 1024) < 20,
              "Eingabezeile maximiert < 2 Prozent");
        TiStatusRect(1280, 1024, 21, &rc);
        CHECK(TiRectPermille(&rc, 1280, 1024) < 20,
              "Statuszeile maximiert < 2 Prozent");
        TiLcdDirtyRect(1280, 1024, &rc);
        CHECK(TiRectPermille(&rc, 1280, 1024) < 150,
              "Display maximiert < 15 Prozent");
        TiLcdDirtyRect(380, 560, &rc);
        CHECK(TiRectPermille(&rc, 380, 560) < 280,
              "Display klein < 28 Prozent");
        /* Eine Taste ist winzig gegen die Fensterflaeche */
        TiKeyDirtyRect(K_1, 1280, 1024, &rc);
        CHECK(TiRectPermille(&rc, 1280, 1024) < 15,
              "Eine Taste maximiert < 1,5 Prozent");
        TiKeyDirtyRect(K_2ND, 380, 560, &rc);
        CHECK(TiRectPermille(&rc, 380, 560) < 30,
              "2nd-Taste klein < 3 Prozent");
        /* Verlaufstafel nur bei breitem Fenster */
        TiHistRect(380, 560, &rc);
        CHECK(TiRectArea(&rc) == 0, "Keine Tafel im kleinen Fenster");
        TiHistRect(1280, 1024, &rc);
        CHECK(TiRectArea(&rc) > 0, "Verlaufstafel maximiert da");
        /* Eingabezeile liegt im Display, Status auch */
        {
            TiRect lcd, edit, stat;
            TiLcdDirtyRect(800, 600, &lcd);
            TiEditLineRect(800, 600, 15, &edit);
            TiStatusRect(800, 600, 15, &stat);
            CHECK(edit.l >= lcd.l && edit.r <= lcd.r
                  && edit.b <= lcd.b && edit.t > lcd.t,
                  "Eingabezeile im Display");
            CHECK(stat.t >= lcd.t && stat.b < edit.t,
                  "Statuszeile oben im Display");
        }
    }

    /* --- Regression 1.5: 1+1 ergab 0, Ziffern komplett ---
     * Johannes (19.12., 1.4): Ergebnisziffern vollstaendig,
     * aber zweimal 1+1 = 0 statt 2. Einzige neue API in 1.4
     * war GrFontMetrics beim Zeichnen; das Vermessen vieler
     * nie gezeichneter Groessen/Stile laesst den Font-
     * Treiber Schriften erzeugen und stoerte auf seinem
     * System den FP-Zustand. 1.5 misst nichts mehr: Die
     * Zeilenhoehe ist eine reine Integer-Obergrenze aus der
     * Nenngroesse. Geprueft wird hier: Obergrenze gross
     * genug fuer fast doppelt so hohe Bison-Schrift, Zeile
     * groesser als die alte Formel nominal + 3 (1.3, dort
     * wurde die 2 abgeschnitten), Ergebnis bleibt ueber dem
     * Eingabe-Streifen, sechs Zeilen passen oder die Ober-
     * flaeche waehlt kleiner, und die Rechnung selbst ist
     * nach simuliertem Layout unveraendert 1+1 = 2. */
    {
        static const word noms[5] = { 18, 14, 12, 10, 9 };
        int ni;
        for (ni = 0; ni < 5; ni++) {
            word n = noms[ni];
            sword lh = TiLcdLineHeight(n);
            /* Box-Obergrenze: anderthalb mal Nenngroesse + 4 */
            CHECK(TiFontBoxBound(n) == (sword) (n + n / 2 + 4),
                  "Box-Obergrenze anderthalb mal Nenngroesse");
            /* Zeile nimmt selbst eine fast doppelt so hohe
             * Schrift (2*n - 2) noch auf, plus Reserve */
            CHECK(lh >= TiFontBoxBound(n) + 5,
                  "Zeile = Box-Obergrenze plus Reserve");
            CHECK(lh > (sword) n + 3,
                  "Zeile hoeher als alte Formel nominal + 3");
            /* Ergebnis-Glyphenbox (Obergrenze) endet ueber
             * dem Eingabe-Streifen, der beim Tippen fuellt */
            CHECK(TiHomeResultBottom(200, lh, TiFontBoxBound(n))
                  <= TiEditStripTop(200, lh),
                  "Ergebnis endet ueber dem Eingabe-Streifen");
            /* Alte Formel haette eine hohe Ziffer (2*n)
             * in den Eingabe-Streifen ragen lassen */
            CHECK(TiHomeResultBottom(200, (sword) n + 3,
                                     (sword) (2 * n))
                  > TiEditStripTop(200, (sword) n + 3),
                  "Alte Zeilenhoehe wuerde Ziffer abschneiden");
        }
        /* Johannes' kleines Fenster: Nenngroesse 14 passt
         * mit der Obergrenzen-Zeile noch sechsmal ins LCD
         * (ca. 165 Punkte), sonst wuerde kleiner gewaehlt */
        CHECK(TiLcdLineFits(165, TiLcdLineHeight(14)),
              "14er Zeile passt sechsmal ins kleine LCD");
        CHECK(TiLcdLineFits(198, 32), "32er Zeile passt in 198 LCD");
        CHECK(!TiLcdLineFits(120, 32), "32er Zeile zu hoch fuer 120");
        /* Rechnung nach simuliertem Layout/Zeichnen: Das
         * Layout ist reine Integer-Rechnung und darf den
         * Rechenzustand nicht anfassen - zweimal 1+1 wie
         * in Johannes' 1.4-Szene, dazu 1234+456. */
        {
            sword sink = 0;
            int rep;
            for (rep = 0; rep < 50; rep++) {
                sink = (sword) (sink + TiLcdLineHeight(14)
                                + TiFontBoxBound(10));
                NEAR(Ev("1+1"), 2, 1e-12,
                     "1+1 = 2 nach Layout-Rechnung");
            }
            CHECK(sink != 0, "Layout-Rechnung lief");
            NEAR(Ev("1+1"), 2, 1e-12, "1+1 zweimal = 2");
            NEAR(Ev("1234+456"), 1690, 1e-9,
                 "1234+456 = 1690 nach Layout");
        }
        /* Dirty-Rechteck der Eingabezeile deckt die volle
         * Zeilenhoehe ab und bleibt im Display */
        {
            TiRect edit, lcd;
            TiLcdDirtyRect(516, 712, &lcd);
            TiEditLineRect(516, 712, TiLcdLineHeight(14), &edit);
            CHECK(edit.b - edit.t >= TiLcdLineHeight(14),
                  "Eingabe-Dirty-Rechteck volle Zeilenhoehe");
            CHECK(edit.t >= lcd.t && edit.b <= lcd.b,
                  "Eingabe-Dirty-Rechteck im Display");
        }
    }


    /* --- Regression 1.6: eigene Soft-Float-Arithmetik ---
     * Johannes (19.12.): Die 2 gab es bei ihm nie, auch
     * nicht in 1.3 - der Bogen war die abgeschnittene 0.
     * Der double-Weg seines Systems (watcomc-Stubs auf dem
     * Float-Stapel der Math-Library) liefert 0. 1.6 rechnet
     * double in eigener Software (tsoft.goh/tsoft.asm).
     * Hier wird sie bitgenau mit der nativen Arithmetik
     * verglichen: feste Werte, Sonderfaelle und Zufalls-
     * Bitmuster, damit 1+1=2 nicht nur fuer 1+1 gilt. */
    {
        static const double vals[] = {
            0, -0.0, 1, -1, 2, 0.5, -0.5, 1690, 1234, 456,
            3.141592653589793, 2.718281828459045, 1e99, 9e99,
            1e-99, 1e300, 1e-300, 123456789.123456789, 0.1,
            0.2, 0.3, 1.0/3, 2.0/3, 65536, 2147483647.0,
            -2147483648.0, 4.9406564584124654e-324,
            2.2250738585072014e-308, 1.7976931348623157e308,
            100, 7, 13, 1e15, 1e16
        };
        int nv = (int) (sizeof(vals) / sizeof(vals[0]));
        int a, b;
        for (a = 0; a < nv; a++) {
            for (b = 0; b < nv; b++) {
                double x = vals[a], y = vals[b], got, want;
                TiDbl tx, ty;
                memcpy(&tx, &x, 8); memcpy(&ty, &y, 8);
                got = 0; { TiDbl r = TiSoftAddSub(tx, ty, 0);
                           memcpy(&got, &r, 8); }
                want = x + y;
                CHECK(isnan(want) ? isnan(got) : memcmp(&got, &want, 8) == 0, "Soft + bitgenau");
                got = 0; { TiDbl r = TiSoftAddSub(tx, ty, 1);
                           memcpy(&got, &r, 8); }
                want = x - y;
                CHECK(isnan(want) ? isnan(got) : memcmp(&got, &want, 8) == 0, "Soft - bitgenau");
                got = 0; { TiDbl r = TiSoftMul(tx, ty);
                           memcpy(&got, &r, 8); }
                want = x * y;
                CHECK(isnan(want) ? isnan(got) : memcmp(&got, &want, 8) == 0, "Soft * bitgenau");
                got = 0; { TiDbl r = TiSoftDiv(tx, ty);
                           memcpy(&got, &r, 8); }
                want = x / y;
                CHECK(isnan(want) ? isnan(got) : memcmp(&got, &want, 8) == 0, "Soft / bitgenau");
                CHECK(TiSoftCmp(tx, ty) == ((x > y) - (x < y)),
                      "Soft Vergleich");
            }
        }
        /* Johannes' Szene direkt in Soft-Arithmetik */
        {
            double eins = 1, got;
            TiDbl t1, r;
            memcpy(&t1, &eins, 8);
            r = TiSoftAddSub(t1, t1, 0);
            memcpy(&got, &r, 8);
            CHECK(got == 2, "Soft 1+1 = 2");
        }
        /* Zufalls-Bitmuster gegen native Arithmetik */
        {
            unsigned long seed = 12345;
            int i;
            for (i = 0; i < 20000; i++) {
                unsigned long long ua, ub;
                double x, y, got, want;
                TiDbl tx, ty, r;
                seed = seed * 1103515245 + 12345;
                ua = ((unsigned long long) seed << 32) |
                     (seed ^ (seed >> 16));
                seed = seed * 1103515245 + 12345;
                ub = ((unsigned long long) seed << 32) |
                     (seed ^ (seed >> 16));
                memcpy(&x, &ua, 8); memcpy(&y, &ub, 8);
                memcpy(&tx, &x, 8); memcpy(&ty, &y, 8);
                r = TiSoftAddSub(tx, ty, 0); memcpy(&got, &r, 8);
                want = x + y;
                CHECK(isnan(want) ? isnan(got)
                                  : memcmp(&got, &want, 8) == 0,
                      "Soft Zufall +");
                r = TiSoftMul(tx, ty); memcpy(&got, &r, 8);
                want = x * y;
                CHECK(isnan(want) ? isnan(got)
                                  : memcmp(&got, &want, 8) == 0,
                      "Soft Zufall *");
                r = TiSoftDiv(tx, ty); memcpy(&got, &r, 8);
                want = x / y;
                CHECK(isnan(want) ? isnan(got)
                                  : memcmp(&got, &want, 8) == 0,
                      "Soft Zufall /");
            }
        }
        /* Ganzzahl-Umwandlungen */
        CHECK(TiSoftToI32(TiSoftFromI32(1690)) == 1690,
              "Soft int rundherum");
        CHECK(TiSoftToI32(TiSoftFromI32(-2147483647L - 1))
              == -2147483647L - 1, "Soft int Minimum");
    }

    /* ---------- Regressionen 1.2: Johannes' Fehler ---------- */
    /* ENTER-Auswertung seiner beiden Eingaben */
    NEAR(Ev("1213+456"), 1669, 1e-9, "1213+456=1669");
    NEAR(Ev("1234+456"), 1690, 1e-9, "1234+456=1690");
    /* Unvollstaendige Y-Funktionen: nur Fehler, nie Absturz */
    EvErr("sin(2"); CHECK(calcError == ERR_SYNTAX, "sin(2 Syntax");
    EvErr("cos(8"); CHECK(calcError == ERR_SYNTAX, "cos(8 Syntax");
    EvErr("sin(");  CHECK(calcError == ERR_SYNTAX, "sin( Syntax");
    EvErr("");      CHECK(calcError != ERR_NONE, "leer Fehler");
    EvErr("<");     CHECK(calcError == ERR_SYNTAX, "nur < Syntax");
    EvErr("<sin(2"); CHECK(calcError == ERR_SYNTAX, "<sin(2 Syntax");
    EvErr("<cos(8"); CHECK(calcError == ERR_SYNTAX, "<cos(8 Syntax");
    /* Jede Praefix-Laenge eines laengeren Ausdrucks darf
     * nur einen Wert oder einen Fehler liefern. */
    {
        const char *full = "sin(2X)+cos(8X)-sqrt(4)/min(3,7)";
        char buf[64];
        int len = slen(full), k, j;
        tiVariables['X' - 'A'].re = 0.5;
        for (k = 0; k <= len; k++) {
            for (j = 0; j < k; j++) buf[j] = full[j];
            buf[k] = 0;
            checks++;
            if (EvErr(buf) == ERR_NONE && !dfinite(Ev(buf))) {
                printf("FEHLER: Praefix %d nicht endlich\n", k);
                fails++;
            }
        }
    }
    /* Funktionen ohne/zu wenige Argumente (lasen uninit.) */
    EvErr("sin()"); CHECK(calcError == ERR_SYNTAX, "sin() Syntax");
    EvErr("cos()"); CHECK(calcError == ERR_SYNTAX, "cos() Syntax");
    EvErr("sqrt()"); CHECK(calcError == ERR_SYNTAX, "sqrt() Syntax");
    NEAR(Ev("min(5)"), 5, 1e-9, "min(5)=5");
    NEAR(Ev("max(5)"), 5, 1e-9, "max(5)=5");
    NEAR(Ev("lcm(5)"), 5, 1e-9, "lcm(5)=5");
    NEAR(Ev("gcd(5)"), 5, 1e-9, "gcd(5)=5");
    EvErr("mod(5)"); CHECK(calcError == ERR_SYNTAX, "mod(5) Syntax");
    EvErr("normalcdf(1)"); CHECK(calcError == ERR_SYNTAX, "normalcdf(1)");
    EvErr("tcdf(1,2)"); CHECK(calcError == ERR_SYNTAX, "tcdf(1,2)");
    EvErr("logBASE(8)"); CHECK(calcError == ERR_SYNTAX, "logBASE(8)");
    /* Selbstbezug der Y-Funktionen darf nicht rekursieren */
    {
        scopy(tiYFunctions[0], "Y1", EXPRMAX); tiYFunctionOn[0] = 1;
        EvalYAt(0, 1);
        CHECK(calcError == ERR_UNDEF, "Y1=Y1 undef");
        scopy(tiYFunctions[0], "Y2", EXPRMAX);
        scopy(tiYFunctions[1], "Y1", EXPRMAX); tiYFunctionOn[1] = 1;
        EvalYAt(0, 1);
        CHECK(calcError == ERR_UNDEF, "Y1<->Y2 undef");
        tiYFunctions[0][0] = 0; tiYFunctions[1][0] = 0;
        tiYFunctionOn[0] = 1; tiYFunctionOn[1] = 1;
    }
    /* Tiefe Schachtelung: definierter Fehler statt Stapel */
    {
        char buf[256];
        int k;
        buf[0] = 0;
        for (k = 0; k < 30; k++) sappend(buf, "sin(", 256);
        sappend(buf, "1", 256);
        for (k = 0; k < 30; k++) sappend(buf, ")", 256);
        EvErr(buf);
        CHECK(calcError == ERR_MEMORY, "30x sin( Memory");
        EvErr("sin(sin(sin(1)))");
        CHECK(calcError == ERR_NONE, "3x sin laeuft");
    }
    /* Ueberlauf: Fehler statt Endlosschleife in FmtNum */
    EvErr("10^308*10");
    CHECK(calcError == ERR_OVERFLOW, "Ueberlauf Overflow");
    {
        char buf[40];
        FmtNum(1e308 * 10, buf);
        CHECK(seq_(buf, "ERR:OVERFLOW"), "FmtNum inf");
    }
    /* Y-Validierung fuer GRAPH/TABLE/TRACE */
    {
        int err = ERR_NONE;
        scopy(tiYFunctions[0], "sin(2", EXPRMAX); tiYFunctionOn[0] = 1;
        CHECK(ValidateYFunc(0) == ERR_SYNTAX, "Validate sin(2");
        CHECK(FirstBadYFunc(&err) == 0 && err == ERR_SYNTAX,
              "FirstBad sin(2");
        scopy(tiYFunctions[0], "sin(2X)", EXPRMAX);
        scopy(tiYFunctions[1], "cos(8", EXPRMAX); tiYFunctionOn[1] = 1;
        CHECK(FirstBadYFunc(&err) == 1, "FirstBad cos(8 an Y2");
        scopy(tiYFunctions[1], "cos(8X)", EXPRMAX);
        CHECK(FirstBadYFunc(&err) == -1, "sin/cos gueltig");
        scopy(tiYFunctions[0], "1/X", EXPRMAX);
        CHECK(ValidateYFunc(0) == ERR_NONE, "1/X trotz Luecke ok");
        scopy(tiYFunctions[0], "sqrt(X)", EXPRMAX);
        CHECK(ValidateYFunc(0) == ERR_NONE, "sqrt(X) trotz Domain ok");
        scopy(tiYFunctions[0], "<sin(2", EXPRMAX);
        CHECK(ValidateYFunc(0) == ERR_SYNTAX, "Validate <sin(2");
        tiYFunctions[0][0] = 0; tiYFunctions[1][0] = 0;
        CHECK(FirstBadYFunc(&err) == -1, "leere Y ok");
    }
    /* Fenster-Pruefung */
    CHECK(TiWindowValid(-10, 10, 1, -10, 10, 1), "Fenster std ok");
    CHECK(!TiWindowValid(-10, 10, 0, -10, 10, 1), "Xscl 0 falsch");
    CHECK(!TiWindowValid(-10, 10, 1e-9, -10, 10, 1), "Xscl winzig");
    CHECK(!TiWindowValid(10, -10, 1, -10, 10, 1), "Fenster umgedreht");
    /* randBin-Deckel */
    EvErr("randBin(1000000000,0.5)");
    CHECK(calcError == ERR_DOMAIN, "randBin riesig Domain");
    /* ENTER-Trefferflaeche in drei Fenstergrössen */
    {
        static const int sizes[3][2] = {
            {280, 420}, {350, 510}, {1280, 1024}
        };
        int si, ki;
        sword bl, bt, br, bb, l, t, r, b;
        for (si = 0; si < 3; si++) {
            BodyRect(sizes[si][0], sizes[si][1], &bl, &bt, &br, &bb);
            for (ki = 0; ki < NKEYS; ki++) {
                KeyRect(ki, bl, bt, br, bb, &l, &t, &r, &b);
                checks++;
                if (KeyAt((l + r) / 2, (t + b) / 2, bl, bt, br, bb)
                    != ki) {
                    printf("FEHLER: Taste %d Mitte Groesse %d\n",
                           ki, si);
                    fails++;
                }
            }
            KeyRect(K_ENTER, bl, bt, br, bb, &l, &t, &r, &b);
            CHECK(KeyAt(r + 2, b + 2, bl, bt, br, bb) == K_ENTER,
                  "ENTER Rand trifft");
            CHECK(KeyAt((l + r) / 2, t - 5, bl, bt, br, bb) == K_ENTER,
                  "ENTER Beschriftungsluecke trifft");
        }
    }

    /* --- 1.3: falsches ERR:OVERFLOW bei 1234+456 ---
     * Johannes' System meldete fuer die einfachste Rechnung
     * ERR:OVERFLOW. Hier: alle MODE-Kombinationen, vergifteter
     * Zustand aus Vorversionen und echte TI-Grenzen. */
    {
        int sci, fix, deg, cplx;
        static const int fixes[4] = { -1, 0, 2, 9 };
        char buf[40];
        for (sci = 0; sci <= 2; sci++)
            for (fix = 0; fix < 4; fix++)
                for (deg = 0; deg <= 1; deg++)
                    for (cplx = 0; cplx <= 2; cplx++) {
                        tiSciNotation = sci; tiFixDecimals = fixes[fix];
                        tiDegreeMode = deg; tiComplexMode = cplx;
                        NEAR(Ev("1+1"), 2, 1e-12, "1+1 alle Modi");
                        NEAR(Ev("0"), 0, 1e-12, "0 alle Modi");
                        NEAR(Ev("1234"), 1234, 1e-9,
                             "1234 allein alle Modi");
                        NEAR(Ev("1/2"), 0.5, 1e-12, "1/2 alle Modi");
                        NEAR(Ev("1234+456"), 1690, 1e-9,
                             "1234+456 alle Modi");
                        NEAR(Ev("1213+456"), 1669, 1e-9,
                             "1213+456 alle Modi");
                        FmtNum(1690, buf);
                        CHECK(!seq_(buf, "ERR:OVERFLOW"),
                              "FmtNum 1690 kein Overflow");
                    }
        tiSciNotation = 0; tiFixDecimals = -1; tiDegreeMode = 0; tiComplexMode = 0;
        /* Formatierung von 1690 in Normal/Sci/Eng/Fix */
        FmtNum(1690, buf);
        CHECK(seq_(buf, "1690"), "FmtNum 1690 normal");
        tiSciNotation = 1; FmtNum(1690, buf);
        CHECK(seq_(buf, "1.69E3"), "FmtNum 1690 sci");
        tiSciNotation = 2; FmtNum(1690, buf);
        CHECK(seq_(buf, "1.69E3"), "FmtNum 1690 eng");
        tiSciNotation = 0; tiFixDecimals = 0; FmtNum(1690, buf);
        CHECK(seq_(buf, "1690"), "FmtNum 1690 fix0");
        tiFixDecimals = 2; FmtNum(1690, buf);
        CHECK(seq_(buf, "1690.00"), "FmtNum 1690 fix2");
        tiFixDecimals = -1;
        /* Vergifteter Zustand: Ans/Variablen nicht endlich,
         * Modus-Werte ausserhalb, Fenster umgedreht, Y1/Y2
         * unvollstaendig aus dem KR-07-Test. Die einfache
         * Rechnung muss trotzdem 1690 geben. */
        tiAnswer.re = 1e308 * 10; tiAnswer.im = tiAnswer.re - tiAnswer.re;
        tiVariables[0].re = tiAnswer.im; tiVariables[0].im = 1e308 * 10;
        tiFixDecimals = 99; tiSciNotation = 77; tiComplexMode = 55; tiDegreeMode = 42;
        tiFunctionMode = 99;
        tiXMin = 10; tiXMax = -10; tiYMin = 5; tiYMax = -5;
        tiXScale = 0; tiYScale = 0;
        scopy(tiYFunctions[0], "sin(2", EXPRMAX); tiYFunctionOn[0] = 1;
        scopy(tiYFunctions[1], "cos(8", EXPRMAX); tiYFunctionOn[1] = 1;
        r = EvalStatement("1+1", out, 80);
        CHECK(r == 0 && seq_(out, "2"),
              "1+1 trotz vergiftetem Zustand");
        r = EvalStatement("0", out, 80);
        CHECK(r == 0 && seq_(out, "0"),
              "0 trotz vergiftetem Zustand");
        r = EvalStatement("1234", out, 80);
        CHECK(r == 0 && seq_(out, "1234"),
              "1234 allein trotz vergiftetem Zustand");
        r = EvalStatement("1/2", out, 80);
        CHECK(r == 0 && seq_(out, "0.5"),
              "1/2 trotz vergiftetem Zustand");
        r = EvalStatement("1234+456", out, 80);
        CHECK(r == 0 && seq_(out, "1690"),
              "1234+456 trotz vergiftetem Zustand");
        r = EvalStatement("1213+456", out, 80);
        CHECK(r == 0 && seq_(out, "1669"),
              "1213+456 trotz vergiftetem Zustand");
        CHECK(tiAnswer.re == 1669, "Ans nur bei Erfolg gesetzt");
        /* Fehler laesst Ans unveraendert */
        r = EvalStatement("1/0", out, 80);
        CHECK(r < 0 && calcError == ERR_DIVZERO && tiAnswer.re == 1669,
              "Ans bei Fehler unveraendert");
        tiYFunctions[0][0] = 0; tiYFunctions[1][0] = 0;
        CalcReset();
        scopy(tiYFunctions[0], "X^2-4", EXPRMAX);
        /* dfinite/doverflow ohne grosse Konstante */
        CHECK(dfinite(1690) && !doverflow(1690), "1690 endlich");
        CHECK(dfinite(0) && !doverflow(0), "0 endlich");
        CHECK(dfinite(-0.5) && !doverflow(-0.5), "-0.5 endlich");
        CHECK(!dfinite(1e308 * 10), "inf nicht endlich");
        CHECK(doverflow(1e308 * 10), "inf Overflow");
        CHECK(doverflow((1e308 * 10) - (1e308 * 10)), "NaN Overflow");
        /* Echte TI-Grenzen: 9.999999999E99 geht, darueber nicht */
        CHECK(EvErr("1E99") == ERR_NONE, "1E99 ok");
        CHECK(EvErr("9E99") == ERR_NONE, "9E99 ok");
        CHECK(EvErr("9.999999999E99") == ERR_NONE,
              "9.999999999E99 ok");
        CHECK(EvErr("-9E99") == ERR_NONE, "-9E99 ok");
        CHECK(EvErr("1E100") == ERR_OVERFLOW, "1E100 Overflow");
        CHECK(EvErr("9E99*9") == ERR_OVERFLOW, "9E99*9 Overflow");
        CHECK(EvErr("9E99+9E99") == ERR_OVERFLOW,
              "9E99+9E99 Overflow");
        CHECK(EvErr("0") == ERR_NONE, "0 ok");
        NEAR(Ev("1/3"), 1.0 / 3.0, 1e-12, "1/3 ok");
        FmtNum(9e99, buf);
        CHECK(!seq_(buf, "ERR:OVERFLOW"), "FmtNum 9E99 ok");
        FmtNum(9e99 * 9, buf);
        CHECK(seq_(buf, "ERR:OVERFLOW"), "FmtNum 8.1E100 Overflow");
    }

    /* --- Regression 1.7: Home-Weg ohne Umwandlungen ---
     * Johannes' Diagnose: 1.6 lief, FP-Test OK, Home 1+1=0.
     * Ursache: fehlende public-Deklarationen in tsoft.asm,
     * Glue band die Stubs still an watcomc. Zusaetzlich
     * nimmt 1.7 die int<->double-Umwandlungen aus dem
     * Home-Weg: Zahlen ganzzahlig einlesen, Ganzzahlen
     * ganzzahlig anzeigen, Endlichkeit aus dem Bitmuester. */
    {
        char hex[17];
        long iv;
        unsigned long u;
        CalcReset();
        /* TiDoubleFromU32 gegen native Umwandlung */
        for (u = 0; u < 100000; u += 37)
            CHECK(TiDoubleFromU32(u) == (double) u,
                  "TiDoubleFromU32 klein");
        CHECK(TiDoubleFromU32(4294967295UL) == 4294967295.0,
              "TiDoubleFromU32 max");
        CHECK(TiDoubleFromU32(1690) == 1690, "TiDoubleFromU32 1690");
        CHECK(TiDoubleFromU32(1) == 1, "TiDoubleFromU32 1");
        /* Ganzzahl aus dem Bitmuester */
        CHECK(TiDoubleIntValue(2, &iv) && iv == 2, "IntValue 2");
        CHECK(TiDoubleIntValue(1690, &iv) && iv == 1690,
              "IntValue 1690");
        CHECK(TiDoubleIntValue(-3, &iv) && iv == -3, "IntValue -3");
        CHECK(TiDoubleIntValue(0, &iv) && iv == 0, "IntValue 0");
        CHECK(!TiDoubleIntValue(0.5, &iv), "IntValue 0.5 nein");
        CHECK(!TiDoubleIntValue(1e15, &iv), "IntValue gross nein");
        /* Hex-Rohwerte fuer die About-Diagnose */
        TiHexDouble(1, hex);
        CHECK(seq_(hex, "3FF0000000000000"), "Hex 1.0");
        TiHexDouble(2, hex);
        CHECK(seq_(hex, "4000000000000000"), "Hex 2");
        TiHexDouble(0, hex);
        CHECK(seq_(hex, "0000000000000000"), "Hex 0");
        /* Parser liest Ziffern ganzzahlig ein */
        CHECK(Ev("1") == 1, "Parser 1 exakt");
        CHECK(Ev("2") == 2, "Parser 2 exakt");
        CHECK(Ev("1+1") == 2, "Parser 1+1 exakt");
        CHECK(Ev("1234+456") == 1690, "Parser 1690 exakt");
        CHECK(Ev("0.5") == 0.5, "Parser 0.5 exakt");
        NEAR(Ev("0.001"), 0.001, 1e-15, "Parser 0.001");
        CHECK(Ev("1.5E3") == 1500, "Parser 1.5E3 exakt");
        CHECK(Ev("123456789") == 123456789, "Parser 9 Stellen");
        NEAR(Ev("3.14159265358979"), 3.1415926535, 1e-9,
             "Parser pi-Stellen");
        CHECK(Ev("10000000000") == 1e10, "Parser 1E10 Stellen");
        /* Home-Weg komplett: Text, Ans, Anzeige */
        r = EvalStatement("1+1", out, 80);
        CHECK(r == 0 && seq_(out, "2") && tiAnswer.re == 2,
              "Home 1+1 Text und Ans");
        r = EvalStatement("2", out, 80);
        CHECK(r == 0 && seq_(out, "2") && tiAnswer.re == 2,
              "Home nur 2");
        r = EvalStatement("Ans", out, 80);
        CHECK(r == 0 && seq_(out, "2"), "Home Ans");
        /* FmtNum-Ganzzahlpfad in Normal/Fix */
        tiSciNotation = 0; tiFixDecimals = -1; FmtNum(2, out);
        CHECK(seq_(out, "2"), "FmtNum 2 ganzzahlig");
        tiFixDecimals = 2; FmtNum(2, out);
        CHECK(seq_(out, "2.00"), "FmtNum 2 fix2 ganzzahlig");
        FmtNum(-3, out);
        CHECK(seq_(out, "-3.00"), "FmtNum -3 fix2 ganzzahlig");
        tiFixDecimals = -1;
        /* Sanitize laesst gueltiges Ans stehen */
        tiAnswer.re = 2; tiAnswer.im = 0; tiFixDecimals = 99; tiSciNotation = 77;
        CalcSanitize();
        CHECK(tiAnswer.re == 2 && tiFixDecimals == -1 && tiSciNotation == 0,
              "Sanitize behaelt gueltiges Ans");
        CalcReset();
    }

    /* --- Uebergangsbild 1.8 (schwarz beim Vollbild) ---
     * Alte Szene mittig in die neue Flaeche: Wachsen gibt
     * positiven Versatz, Schrumpfen negativen, gleiche
     * Groesse null. */
    CHECK(TiTransitionOffset(800, 350) == 225,
          "Uebergang wachsen mittig");
    CHECK(TiTransitionOffset(350, 800) == -225,
          "Uebergang schrumpfen mittig");
    CHECK(TiTransitionOffset(510, 510) == 0,
          "Uebergang gleiche Groesse");
    CHECK(TiTransitionOffset(801, 350) == 225,
          "Uebergang ungerade Differenz");

    /* --- Schneller Vollbild-Wechsel 1.9.2 ---
     * Uebergang: Nur die Streifen um die alte Szene
     * werden gefuellt, nicht mehr die ganze Flaeche
     * unter ihr. Hintergrund: Nur die sichtbaren Reste
     * um Gehaeuse/Tafeln, Eckenquadrate der Rundungen
     * eingeschlossen, Mittelpunkte ausgeschlossen. */
    {
        TiRect rc[32];
        int n, a, b;
        sdword area;
        /* Wachsen 350x510 -> 640x480: alte Szene deckt
         * 350x480 in der Mitte ab, Rest sind zwei
         * Seitenstreifen von je 145x480. */
        n = TiTransitionFillRects(640, 480, 350, 510, rc);
        area = 0;
        for (a = 0; a < n; a++) area += TiRectArea(&rc[a]);
        CHECK(n == 2 && area == 2 * 145 * 480,
              "Uebergang wachsen nur Seitenstreifen");
        /* Schrumpfen 640x480 -> 350x510: oben/unten je
         * 350x15, weil die alte Szene flacher ist. */
        n = TiTransitionFillRects(350, 510, 640, 480, rc);
        area = 0;
        for (a = 0; a < n; a++) area += TiRectArea(&rc[a]);
        CHECK(n == 2 && area == 2 * 350 * 15,
              "Uebergang schrumpfen nur Randstreifen");
        /* Alte Szene groesser in beiden Richtungen: gar
         * keine Fuellung noetig. */
        n = TiTransitionFillRects(350, 510, 640, 600, rc);
        CHECK(n == 0, "Uebergang alte Szene deckt alles");
        /* Hintergrund Vollbild und Fenster: Flaeche klein
         * gegenueber dem Fenster, Rechtecke im Fenster
         * und paarweise ohne Ueberlappung. */
        for (b = 0; b < 2; b++) {
            sword W = b ? 350 : 640;
            sword H = b ? 510 : 480;
            int ok = 1;
            n = TiBackgroundRects(W, H, rc, 32);
            area = 0;
            for (a = 0; a < n; a++) {
                int c;
                area += TiRectArea(&rc[a]);
                if (rc[a].l < 0 || rc[a].t < 0
                    || rc[a].r > W || rc[a].b > H
                    || rc[a].r <= rc[a].l
                    || rc[a].b <= rc[a].t)
                    ok = 0;
                for (c = a + 1; c < n; c++)
                    if (rc[a].l < rc[c].r && rc[c].l < rc[a].r
                        && rc[a].t < rc[c].b && rc[c].t < rc[a].b)
                        ok = 0;
            }
            CHECK(n > 0 && ok && area > 0
                  && area < (sdword) W * H / 6,
                  b ? "Hintergrund Fenster nur Reste"
                    : "Hintergrund Vollbild nur Reste");
            printf("  Hintergrund %dx%d: %d Rechtecke, "
                   "%ld von %ld Punkten\n",
                   W, H, n, (long) area, (long) W * H);
        }
        /* Ecken der Rundungen gehoeren zum Hintergrund,
         * Gehaeuse-/Tafelmitte nicht (640x480). */
        n = TiBackgroundRects(640, 480, rc, 32);
        {
            static const sword pts[5][2] = {
                { 0, 0 }, { 639, 479 }, { 176, 4 },
                { 8, 8 }, { 631, 471 }
            };
            int ok = 1;
            for (a = 0; a < 5; a++) {
                int found = 0;
                for (b = 0; b < n; b++)
                    if (pts[a][0] >= rc[b].l
                        && pts[a][0] < rc[b].r
                        && pts[a][1] >= rc[b].t
                        && pts[a][1] < rc[b].b)
                        found = 1;
                if (!found) ok = 0;
            }
            for (b = 0; b < n; b++)
                if ((320 >= rc[b].l && 320 < rc[b].r
                     && 240 >= rc[b].t && 240 < rc[b].b)
                    || (88 >= rc[b].l && 88 < rc[b].r
                        && 240 >= rc[b].t && 240 < rc[b].b))
                    ok = 0;
            CHECK(ok, "Hintergrund Ecken ja, Mitten nein");
        }
        /* Zu kleines out: -1 statt Loch im Bild. */
        CHECK(TiBackgroundRects(640, 480, rc, 1) == -1,
              "Hintergrund Rueckfall bei kleinem Puffer");
    }

    printf("%d Pruefungen, %d Fehler\n", checks, fails);
    return fails;
}
