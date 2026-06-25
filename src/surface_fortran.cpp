#include <Rcpp.h>

// Declare the Fortran routine with C linkage. It was compiled with bind(C),
// so the symbol name is exactly "fsum" and the argument types are the C
// equivalents of the Fortran declarations.
extern "C" {
  void fsum(const double* x, int n, double* total);
}

//' Sum a Vector with a Fortran Routine
//'
//' Passes a numeric vector to a _Fortran_ routine that returns its sum, and
//' surfaces the result in _R_ through _Rcpp_.
//'
//' @param x A `numeric` vector.
//'
//' @return
//' A single `numeric` value, the sum of the elements of `x`.
//'
//' @examples
//' fortran_sum(1:10)
//'
//' @export
// [[Rcpp::export]]
double fortran_sum(Rcpp::NumericVector x) {
  int n = x.size();
  double total = 0.0;

  // Hand the underlying double buffer and the length to the Fortran routine.
  fsum(x.begin(), n, &total);

  return total;
}
