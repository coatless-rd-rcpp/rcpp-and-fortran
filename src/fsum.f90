! Sum the elements of a double-precision array.
!
! The routine is exposed to C (and therefore to C++/Rcpp) through the
! iso_c_binding module and the bind(C) attribute, which fix the symbol name and
! the argument types so the C++ side can call it without guessing the compiler's
! name-mangling convention.
subroutine fsum(x, n, total) bind(C, name = "fsum")
  use, intrinsic :: iso_c_binding, only : c_double, c_int
  implicit none

  integer(c_int), intent(in), value :: n        ! length, passed by value
  real(c_double), intent(in)        :: x(n)      ! input array, passed by reference
  real(c_double), intent(out)       :: total     ! result, passed by reference

  integer :: i

  total = 0.0_c_double
  do i = 1, n
    total = total + x(i)
  end do
end subroutine fsum
