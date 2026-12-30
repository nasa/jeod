/*******************************************************************************

Purpose:
  (JPL GRAIL GL1800F lunar gravity field truncated to degree and order 150.)

References:
  (https://pds-geosciences.wustl.edu/grail/grail-l-lgrs-5-rdr-v1/grail_1001/shadr/jggrx_1800f_sha.lbl)

Assumptions and Limitations:
  ((1. Use with the DE440 lunar principal axes frame. For DE421 use moon_GRAIL150.)
   (2. Coefficients are fully normalized and static. C20 excludes the permanent tide.))

*******************************************************************************/

#define JEOD_FRIEND_CLASS SphericalHarmonicsGravitySource_moon_GRAIL150_DE440_default_data

#include "../include/moon_GRAIL150_DE440.hh"
#include "environment/gravity/include/spherical_harmonics_gravity_source.hh"
#include "utils/memory/include/jeod_alloc.hh"

//! Namespace jeod
namespace jeod
{

void SphericalHarmonicsGravitySource_moon_GRAIL150_DE440_default_data::initialize(
    SphericalHarmonicsGravitySource * source)
{
    constexpr unsigned int degree = 150;
    // Rows are (Cnm, Snm) pairs, ordered by degree then order, starting at (2,0).
    static constexpr double coefficients[][2] = {
#include "moon_GRAIL150_DE440.inc"
    };
    static_assert(sizeof(coefficients) / sizeof(coefficients[0]) == (degree + 1) * (degree + 2) / 2 - 3,
                  "Unexpected number of GL1800F coefficient pairs");

    source->name = "Moon";
    source->degree = degree;
    source->order = degree;
    source->mu = 4902.8003063302e9; // m^3/s^2
    source->radius = 1738000.0;     // m
    source->tide_free = true;
    source->tide_free_delta = 0.0;
    source->Cnm = JEOD_ALLOC_PRIM_ARRAY(degree + 1, double *);
    source->Snm = JEOD_ALLOC_PRIM_ARRAY(degree + 1, double *);
    for(unsigned int n = 2; n <= degree; ++n)
    {
        // The monopole is represented by mu. Both degree-one terms are zero.
        const unsigned int offset = n * (n + 1) / 2 - 3;
        source->Cnm[n] = JEOD_ALLOC_PRIM_ARRAY(n + 1, double);
        source->Snm[n] = JEOD_ALLOC_PRIM_ARRAY(n + 1, double);
        for(unsigned int m = 0; m <= n; ++m)
        {
            source->Cnm[n][m] = coefficients[offset + m][0];
            source->Snm[n][m] = coefficients[offset + m][1];
        }
    }
}

} // namespace jeod
