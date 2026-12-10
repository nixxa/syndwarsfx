/******************************************************************************/
// Bullfrog Ariadne Pathfinding Library - for use to remake classic games like
// Syndicate Wars, Magic Carpet, Genewars or Dungeon Keeper.
/******************************************************************************/
/** @file delaunay.c
 *     Triangulation optimization support using Delaunay algorithm.
 * @par Purpose:
 *     Implement the Delaunay mesh optimization for triangulation purposes.
 * @par Comment:
 *     None.
 * @author   Tomasz Lis
 * @date     29 Sep 2023 - 02 Jan 2024
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "delaunay.h"

#include <limits.h>
#include <stdlib.h>
#include "bfmemut.h"
#include "triangls.h"
#include "tringops.h"
#include "trstate.h"
#include "trlog.h"
/******************************************************************************/

extern ubyte tag_current; // = 255;
extern ubyte routeTags[8000];
extern const int MOD3[];

static sbyte delaunay_compare_mul(s32 a1, s32 b1, s32 a2, s32 b2)
{
    s64 m1 = (s64)a1 * (s64)b1;
    s64 m2 = (s64)a2 * (s64)b2;
    if (m1 > m2) return 1;
    if (m1 < m2) return -1;
    return 0;
}

int optimise_heuristic(int tri, int cor)
{
#if 0
    int ret;
    asm volatile ("call ASM_optimise_heuristic\n"
        : "=r" (ret) : "a" (tri), "d" (cor));
    return ret;
#endif
    struct TrTriangle *p_tri1;
    struct TrTriangle *p_tri2;
    struct TrPoint *p_ptA;
    struct TrPoint *p_ptB;
    struct TrPoint *p_ptC;
    struct TrPoint *p_ptD;
    TrTriangId tri2;
    TrTipId cor2;
    s64 dx_cd, dy_cd, dx_ab, dy_ab;

    if (tri < 0 || tri >= triangulation[0].ix_Triangles)
        return 0;

    p_tri1 = &triangulation[0].Triangles[tri];
    tri2 = p_tri1->tri[cor];
    if (tri2 < 0)
        return 0;

    cor2 = link_find(tri2, tri);
    if (cor2 < 0)
        return 0;

    p_tri2 = &triangulation[0].Triangles[tri2];
    if (p_tri1->solid != p_tri2->solid)
        return 0;
    if ((p_tri1->enter & (1 << cor)) == 0 || (p_tri2->enter & (1 << cor2)) == 0)
        return 0;

    p_ptA = &triangulation[0].Points[p_tri1->point[MOD3[cor]]];
    p_ptB = &triangulation[0].Points[p_tri1->point[MOD3[cor + 1]]];
    p_ptC = &triangulation[0].Points[p_tri1->point[MOD3[cor + 2]]];
    p_ptD = &triangulation[0].Points[p_tri2->point[MOD3[cor2 + 2]]];

    if (delaunay_compare_mul(p_ptA->x - p_ptC->x, p_ptD->y - p_ptA->y,
      p_ptA->y - p_ptC->y, p_ptD->x - p_ptA->x) >= 0)
        return 0;

    if (delaunay_compare_mul(p_ptB->x - p_ptC->x, p_ptD->y - p_ptB->y,
      p_ptB->y - p_ptC->y, p_ptD->x - p_ptB->x) <= 0)
        return 0;

    dx_cd = (s64)p_ptC->x - p_ptD->x;
    dy_cd = (s64)p_ptC->y - p_ptD->y;
    dx_ab = (s64)p_ptA->x - p_ptB->x;
    dy_ab = (s64)p_ptA->y - p_ptB->y;

    return (dx_cd * dx_cd + dy_cd * dy_cd < dx_ab * dx_ab + dy_ab * dy_ab) ? 1 : 0;
}

void delaunay_step(void)
{
#if 0
    asm volatile ("call ASM_delaunay_step\n"
        :  :  : "eax" );
#else
    uint n_optimised;
    int tri;
    int cor;

    tag_current++;
    if (tag_current == 0) {
        LbMemorySet(routeTags, 0, 8000);
        tag_current = 1;
    }

    do
    {
        n_optimised = 0;
        for (tri = 0; tri < triangulation[0].ix_Triangles; tri++)
        {
            struct TrTriangle *p_tri;

            p_tri = &triangulation[0].Triangles[tri];
            if (p_tri->solid == 255)
                continue;
            for (cor = 0; cor < 3; cor++)
            {
                if (optimise_heuristic(tri, cor)) {
                    break;
                }
            }
            if (cor >= 3)
                continue;
            edge_rotateAC(tri, cor);
            ++n_optimised;
            routeTags[tri] = tag_current;
        }
    }
    while (n_optimised > 0);
#endif
}

/******************************************************************************/
