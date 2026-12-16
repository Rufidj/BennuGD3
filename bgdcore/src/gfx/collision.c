/*
 *  Colision entre objetos (cajas y circulos, con escala, rotacion y espejo). Portado de libmod_gfx/m_collision.c.
 *
 *  El estado del recorrido, la caja virtual y el resultado viven en el componente `o->collider` (struct bgc_collider, con el
 *  locals del DCB: la capa BGD los copia. Los objetos sin componente de render no colisionan.
 */
#include <bgdcore/bgdcore.h>
#include "gfx_priv.h"
#include <stdlib.h>
#include <math.h>

typedef struct {
    bgc_cbox cbox;
    double  vertices[8];
    bgc_box limits;
} __cbox_info;

typedef struct {
    double x;
    double y;
    int64_t width;
    int64_t height;
    double  center_x;
    double  center_y;
    double  scale_x;
    double  scale_y;
    int64_t flags;
    double  c; // cos
    double  s; // sin
    double  cn; // cos normalize
    double  sn; // sin normalize
    double  sx, sy;
    int64_t ncboxes;
    __cbox_info * cboxes;
    int64_t ncboxes_box;
    int64_t ncboxes_circle;
} __obj_col_info;

/* --------------------------------------------------------------------------- */

#define clamp(a,b,c) ( a < b ? b : a > c ? c : a )

/* --------------------------------------------------------------------------- */

#define in_radius_box_circle(x,y,x2,y2,radius)              ((x-x2)*(x-x2)+(y-y2)*(y-y2))<((radius)*(radius))
#define in_radius_circle_circle(x,y,x2,y2,radius,radius2)   ((x-x2)*(x-x2)+(y-y2)*(y-y2))<((radius+radius2)*(radius+radius2))

#define FREE(a) free(a);a=NULL

/* --------------------------------------------------------------------------- */
// scale must be with decimal points

/* caja virtual del objeto; sin componente de colision, la de por defecto */
static const bgc_collider * col_box_of( const bgc_instance * o ) {
    static const bgc_collider none = { -1, 0, 0, 0, 0, 0, 0, 0, BGC_POINT_UNDEFINED, BGC_POINT_UNDEFINED, 0, 0, 0, 0, 0, 0, 0 };
    return o->collider ? ( const bgc_collider * ) o->collider : &none;
}

static inline void __calculate_shape( __obj_col_info * oci )
{
    int i;

    double  lef_x, top_y, rig_x, bot_y,
            delta_x, delta_y;

#define CALCULATE_SHAPE_BOX \
                    lef_x = oci->scale_x * ( oci->cboxes[i].cbox.x - oci->center_x ); \
                    rig_x = oci->scale_x * ( oci->cboxes[i].cbox.width - 1 ) + lef_x; \
                    top_y = oci->scale_y * ( oci->cboxes[i].cbox.y - oci->center_y ); \
                    bot_y = oci->scale_y * ( oci->cboxes[i].cbox.height - 1 ) + top_y; \
                    oci->cboxes[i].vertices[0] = ( lef_x * oci->c + top_y * oci->s ) * oci->sx + oci->x; \
                    oci->cboxes[i].vertices[1] = ( lef_x * oci->s - top_y * oci->c ) * oci->sy + oci->y; \
                    oci->cboxes[i].vertices[2] = ( rig_x * oci->c + top_y * oci->s ) * oci->sx + oci->x; \
                    oci->cboxes[i].vertices[3] = ( rig_x * oci->s - top_y * oci->c ) * oci->sy + oci->y; \
                    oci->cboxes[i].vertices[4] = ( rig_x * oci->c + bot_y * oci->s ) * oci->sx + oci->x; \
                    oci->cboxes[i].vertices[5] = ( rig_x * oci->s - bot_y * oci->c ) * oci->sy + oci->y; \
                    oci->cboxes[i].vertices[6] = ( lef_x * oci->c + bot_y * oci->s ) * oci->sx + oci->x; \
                    oci->cboxes[i].vertices[7] = ( lef_x * oci->s - bot_y * oci->c ) * oci->sy + oci->y;

#define CALCULATE_SHAPE_CIRCLE \
                    delta_x = oci->scale_x * ( oci->cboxes[i].cbox.x - oci->center_x ); \
                    delta_y = oci->scale_y * ( oci->cboxes[i].cbox.y - oci->center_y ); \
                    oci->cboxes[i].vertices[0] = ( delta_x * oci->c + delta_y * oci->s ) * oci->sx + oci->x; \
                    oci->cboxes[i].vertices[1] = ( delta_x * oci->s - delta_y * oci->c ) * oci->sy + oci->y;

    if ( oci->ncboxes_box && oci->ncboxes_circle ) {
        for ( i = 0; i < oci->ncboxes; i++ ) {
            switch ( oci->cboxes[i].cbox.shape ) {
                case BGC_BITMAP_CB_SHAPE_BOX:
                    CALCULATE_SHAPE_BOX
                    break;

                case BGC_BITMAP_CB_SHAPE_CIRCLE:
                    CALCULATE_SHAPE_CIRCLE
                    break;
            }
        }
    } else if ( oci->ncboxes_box ) {
        for ( i = 0; i < oci->ncboxes; i++ ) {
            CALCULATE_SHAPE_BOX
        }
    } else if ( oci->ncboxes_circle ) {
        for ( i = 0; i < oci->ncboxes; i++ ) {
            CALCULATE_SHAPE_CIRCLE
        }
    }
}

/* --------------------------------------------------------------------------- */

static inline void __normalize_circle( double * vertices, __obj_col_info * oci, double * normalized_vertices ) {
    double x1 = vertices[0] - oci->x;
    double y1 = vertices[1] - oci->y;

    normalized_vertices[0] = ( x1 * oci->cn - y1 * oci->sn ) + oci->x;
    normalized_vertices[1] = ( x1 * oci->sn + y1 * oci->cn ) + oci->y;
}

/* --------------------------------------------------------------------------- */

static inline void __normalize_box( double * vertices, __obj_col_info * oci, double * normalized_vertices ) {
    double x1 = vertices[0] - oci->x;
    double y1 = vertices[1] - oci->y;
    double x2 = vertices[2] - oci->x;
    double y2 = vertices[3] - oci->y;
    double x3 = vertices[4] - oci->x;
    double y3 = vertices[5] - oci->y;
    double x4 = vertices[6] - oci->x;
    double y4 = vertices[7] - oci->y;

    normalized_vertices[0] = ( x1 * oci->cn - y1 * oci->sn ) + oci->x;
    normalized_vertices[1] = ( x1 * oci->sn + y1 * oci->cn ) + oci->y;
    normalized_vertices[2] = ( x2 * oci->cn - y2 * oci->sn ) + oci->x;
    normalized_vertices[3] = ( x2 * oci->sn + y2 * oci->cn ) + oci->y;
    normalized_vertices[4] = ( x3 * oci->cn - y3 * oci->sn ) + oci->x;
    normalized_vertices[5] = ( x3 * oci->sn + y3 * oci->cn ) + oci->y;
    normalized_vertices[6] = ( x4 * oci->cn - y4 * oci->sn ) + oci->x;
    normalized_vertices[7] = ( x4 * oci->sn + y4 * oci->cn ) + oci->y;
}

/* --------------------------------------------------------------------------- */

static inline void __get_vertices_projection( double * normalized_vertices, bgc_box * limits ) {
    limits->x = limits->x2 = normalized_vertices[0];
    limits->y = limits->y2 = normalized_vertices[1];

    if ( limits->x  > normalized_vertices[2] ) limits->x  = normalized_vertices[2];
    if ( limits->x2 < normalized_vertices[2] ) limits->x2 = normalized_vertices[2];
    if ( limits->y  > normalized_vertices[3] ) limits->y  = normalized_vertices[3];
    if ( limits->y2 < normalized_vertices[3] ) limits->y2 = normalized_vertices[3];
    if ( limits->x  > normalized_vertices[4] ) limits->x  = normalized_vertices[4];
    if ( limits->x2 < normalized_vertices[4] ) limits->x2 = normalized_vertices[4];
    if ( limits->y  > normalized_vertices[5] ) limits->y  = normalized_vertices[5];
    if ( limits->y2 < normalized_vertices[5] ) limits->y2 = normalized_vertices[5];
    if ( limits->x  > normalized_vertices[6] ) limits->x  = normalized_vertices[6];
    if ( limits->x2 < normalized_vertices[6] ) limits->x2 = normalized_vertices[6];
    if ( limits->y  > normalized_vertices[7] ) limits->y  = normalized_vertices[7];
    if ( limits->y2 < normalized_vertices[7] ) limits->y2 = normalized_vertices[7];
}

/* --------------------------------------------------------------------------- */

static inline void __calculate_box_limits( __obj_col_info * oci ) {
    int i;
    for ( i = 0; i < oci->ncboxes; i++ ) {
        if ( oci->cboxes[i].cbox.shape == BGC_BITMAP_CB_SHAPE_BOX ) {
            if ( oci->flags & BGC_B_HMIRROR ) {
                oci->cboxes[i].limits.x2 = oci->x + oci->scale_x * ( oci->center_x - oci->cboxes[i].cbox.x );
                oci->cboxes[i].limits.x = oci->cboxes[i].limits.x2 - oci->scale_x * ( oci->cboxes[i].cbox.width - 1 );
            } else {
                oci->cboxes[i].limits.x = oci->x + oci->scale_x * ( oci->cboxes[i].cbox.x - oci->center_x );
                oci->cboxes[i].limits.x2 = oci->cboxes[i].limits.x + oci->scale_x * ( oci->cboxes[i].cbox.width - 1 );
            }

            if ( oci->flags & BGC_B_VMIRROR ) {
                oci->cboxes[i].limits.y2 = oci->y + oci->scale_y * ( oci->center_y - oci->cboxes[i].cbox.y );
                oci->cboxes[i].limits.y = oci->cboxes[i].limits.y2 - oci->scale_y * ( oci->cboxes[i].cbox.height - 1 );
            } else {
                oci->cboxes[i].limits.y = oci->y + oci->scale_y * ( oci->cboxes[i].cbox.y - oci->center_y );
                oci->cboxes[i].limits.y2 = oci->cboxes[i].limits.y + oci->scale_y * ( oci->cboxes[i].cbox.height - 1 );
            }
        }
    }
}

/* --------------------------------------------------------------------------- */

static int __get_proc_info(
        bgc_instance * proc,
        __obj_col_info * oci // Box
) {
    bgc_graph * graph;

    graph = bgc_gfx_instance_graph( proc );
    if ( !graph ) return 0;

    oci->scale_x = (((bgc_render *)(proc)->render)->size_x);
    oci->scale_y = (((bgc_render *)(proc)->render)->size_y);
    if ( oci->scale_x == 100.0 && oci->scale_y == 100.0 ) oci->scale_x = oci->scale_y = (((bgc_render *)(proc)->render)->size);

    oci->scale_x /= 100.0;
    oci->scale_y /= 100.0;

    if ( oci->scale_x < 0.0 ) oci->scale_x = 0.0;
    if ( oci->scale_y < 0.0 ) oci->scale_y = 0.0;

    oci->x = (((bgc_render *)(proc)->render)->x);
    oci->y = (((bgc_render *)(proc)->render)->y);

    BGC_RESOLXY( proc, oci->x, oci->y );

    oci->width  = (((bgc_render *)(proc)->render)->clip.w);
    oci->height = (((bgc_render *)(proc)->render)->clip.h);

    if ( !oci->width || !oci->height ) {
        oci->width  = graph->width;
        oci->height = graph->height;
    }

    /* Calculate the graphic center */

    oci->center_x = (((bgc_render *)(proc)->render)->center.x) ;
    oci->center_y = (((bgc_render *)(proc)->render)->center.y) ;
    if ( oci->center_x == BGC_POINT_UNDEFINED || oci->center_y == BGC_POINT_UNDEFINED ) {
        if ( graph->ncpoints && graph->cpoints[0].x != BGC_CPOINT_UNDEFINED ) {
            oci->center_x = graph->cpoints[0].x;
            oci->center_y = graph->cpoints[0].y;
        } else {
            oci->center_x = oci->width  / 2.0;
            oci->center_y = oci->height / 2.0;
        }
    }

    int64_t angle = (((bgc_render *)(proc)->render)->angle);
    oci->flags = (((bgc_render *)(proc)->render)->flags);

    oci->c = bgc_cos_deg( angle );
    oci->s = bgc_sin_deg( angle );
    oci->sx = 1;
    oci->sy = -1;

    if ( oci->flags & BGC_B_HMIRROR ) { angle = -angle; oci->sx = -1; }
    if ( oci->flags & BGC_B_VMIRROR ) { angle = -angle; oci->sy = 1; }

    oci->cn = bgc_cos_deg( angle );
    oci->sn = bgc_sin_deg( angle );

    int i;
    if ( graph->ncboxes ) {
        oci->cboxes = malloc( graph->ncboxes * sizeof( __cbox_info ) );
        if ( !oci->cboxes ) return 0;
        oci->ncboxes = graph->ncboxes;
        for ( i = 0; i < oci->ncboxes; i++ ) oci->cboxes[i].cbox = graph->cboxes[i];
    } else { // No graph cbox defined, use a virtual cbox
        oci->cboxes = malloc( sizeof( __cbox_info ) );
        if ( !oci->cboxes ) return 0;
        oci->ncboxes = 1;
        oci->cboxes->cbox.code   = -1;
        oci->cboxes->cbox.shape  = ( col_box_of( proc )->shape );
        oci->cboxes->cbox.x      = ( col_box_of( proc )->cbox_x );
        oci->cboxes->cbox.y      = ( col_box_of( proc )->cbox_y );
        oci->cboxes->cbox.width  = ( col_box_of( proc )->cbox_width );
        oci->cboxes->cbox.height = ( col_box_of( proc )->cbox_height );
    }

    oci->ncboxes_box = 0;
    oci->ncboxes_circle = 0;

    for ( i = 0; i < oci->ncboxes; i++ ) {
        switch ( oci->cboxes[i].cbox.shape ) {
            case BGC_BITMAP_CB_SHAPE_BOX:
            default:
                oci->cboxes[i].cbox.x = ( oci->cboxes[i].cbox.x == BGC_POINT_UNDEFINED ) ? 0 : oci->cboxes[i].cbox.x;
                oci->cboxes[i].cbox.y = ( oci->cboxes[i].cbox.y == BGC_POINT_UNDEFINED ) ? 0 : oci->cboxes[i].cbox.y;
                oci->cboxes[i].cbox.width = ( oci->cboxes[i].cbox.width < 1 ) ? oci->width : oci->cboxes[i].cbox.width;
                oci->cboxes[i].cbox.height = ( oci->cboxes[i].cbox.height < 1 ) ? oci->height : oci->cboxes[i].cbox.height;
                oci->ncboxes_box++;
                break;

            case BGC_BITMAP_CB_SHAPE_CIRCLE:
                oci->cboxes[i].cbox.x = ( oci->cboxes[i].cbox.x == BGC_POINT_UNDEFINED ) ? oci->center_x : oci->cboxes[i].cbox.x;
                oci->cboxes[i].cbox.y = ( oci->cboxes[i].cbox.y == BGC_POINT_UNDEFINED ) ? oci->center_y : oci->cboxes[i].cbox.y;

                // Width is radius
                if ( oci->cboxes[i].cbox.width < 1 ) {
                    switch ( oci->cboxes[i].cbox.width ) {
                        case BGC_BITMAP_CB_CIRCLE_GRAPH_SIZE:
                        case BGC_BITMAP_CB_CIRCLE_GRAPH_AVERAGE_SIZE:
                        default:
                            oci->cboxes[i].cbox.width = 0.5 + ( oci->width + oci->height ) / 4.0;
                            break;

                        case BGC_BITMAP_CB_CIRCLE_GRAPH_WIDTH:
                            oci->cboxes[i].cbox.width = 0.5 + oci->width / 2.0;
                            break;

                        case BGC_BITMAP_CB_CIRCLE_GRAPH_HEIGHT:
                            oci->cboxes[i].cbox.width = 0.5 + oci->height / 2.0;
                            break;

                        case BGC_BITMAP_CB_CIRCLE_GRAPH_MIN_SIZE:
                            oci->cboxes[i].cbox.width = 0.5 + MIN( oci->width, oci->height ) / 2.0;
                            break;

                        case BGC_BITMAP_CB_CIRCLE_GRAPH_MAX_SIZE:
                            oci->cboxes[i].cbox.width = 0.5 + MAX( oci->width, oci->height ) / 2.0;
                            break;
                    }
                }
                oci->ncboxes_circle++;
                break;
        }
    }

    return 1;
}

/* --------------------------------------------------------------------------- */

static int __get_mouse_info( __obj_col_info * oci ) {

    oci->x = bgc_input_get_state()->mouse.x;
    oci->y = bgc_input_get_state()->mouse.y;

    if ( oci->x > bgc_gfx_scr_width || oci->y > bgc_gfx_scr_height || oci->x < 0 || oci->y < 0 ) return 0;

    oci->scale_x = 1.0;
    oci->scale_y = 1.0;

    oci->width  = 1;
    oci->height = 1;

    /* Calculate the graphic center */

    oci->center_x = 0;
    oci->center_y = 0;

    oci->flags = 0;

    oci->cn = oci->c = bgc_cos_deg( 0 );
    oci->sn = oci->s = bgc_sin_deg( 0 );
    oci->sx = 1;
    oci->sy = -1;

    oci->cboxes = malloc( sizeof( __cbox_info ) );
    if ( !oci->cboxes ) return 0;
    oci->ncboxes = 1;
    oci->cboxes->cbox.code   = -1;
    oci->cboxes->cbox.shape  = BGC_BITMAP_CB_SHAPE_BOX;
    oci->cboxes->cbox.x      = 0;
    oci->cboxes->cbox.y      = 0;
    oci->cboxes->cbox.width  = 1;
    oci->cboxes->cbox.height = 1;

    oci->ncboxes_box = 1;
    oci->ncboxes_circle = 0;

    return 1;
}

/* --------------------------------------------------------------------------- */

static inline int __is_collision_box_circle( bgc_box * limits, int64_t radius, double * normalized_vertices ) {
    double closest_x, closest_y;

    // Find the unrotated closest x point from center of unrotated circle
    closest_x = clamp( normalized_vertices[0], limits->x, limits->x2 );

    // Find the unrotated closest y point from center of unrotated circle
    closest_y = clamp( normalized_vertices[1], limits->y, limits->y2 );

    return in_radius_box_circle( closest_x, closest_y, normalized_vertices[0], normalized_vertices[1], radius );
}

/* --------------------------------------------------------------------------- */

static inline int __is_collision_circle_circle( int64_t radiusA, double * verticesA, int64_t radiusB, double * verticesB ) {
    return in_radius_circle_circle( verticesA[0], verticesA[1], verticesB[0], verticesB[1], radiusA, radiusB );
}

/* --------------------------------------------------------------------------- */
/*  ociA is precalculated, is collider */

static inline int __check_collision( __obj_col_info * ociA, __obj_col_info * ociB, int64_t * idxA, int64_t * idxB, int64_t * cbox_result_code, int64_t * penetration ) {
    int collisionA, collisionB;
    int64_t shapeA, shapeB;
    bgc_box projectionA, projectionB;
    double normalized_verticesA[8], normalized_verticesB[8], normalized_verticesC[8];
    int64_t top, bottom, left, right, minx, miny, px = 0, py = 0, _px, _py;

    // Get real vertices
    __calculate_shape( ociB );
    if ( ociB->ncboxes_box ) __calculate_box_limits( ociB );

#define __NORMALIZE_BOX(A,B,idxA) \
                __normalize_box( oci##A->cboxes[idxA].vertices, oci##B, normalized_vertices##A ); /* Normalize B Box axis */ \
                __get_vertices_projection( normalized_vertices##A, &projection##A ); /* Get limits */

#define __NORMALIZE_CIRCLE(A,B,idxA) \
                __normalize_circle( oci##A->cboxes[idxA].vertices, oci##B, normalized_vertices##A ); /* Normalize B Box axis */

#define __CHECK_LIMITS(A,B,idxA,idxB) \
                collision##A = !( projection##A.x  > oci##B->cboxes[idxB].limits.x2 || \
                                  projection##A.x2 < oci##B->cboxes[idxB].limits.x  || \
                                  projection##A.y  > oci##B->cboxes[idxB].limits.y2 || \
                                  projection##A.y2 < oci##B->cboxes[idxB].limits.y  );

#define __CHECK_COLLISION_BOX_BOX(A,B,idxA,idxB) \
                __CHECK_LIMITS(A,B,idxA,idxB) \
                /* If not collisionA then don't need check for second box */ \
                if ( collisionA ) { \
                    __NORMALIZE_BOX(B,A,idxB) \
                    __CHECK_LIMITS(B,A,idxB,idxA) \
                    if ( collisionB ) { \
                        left   = ( projection##B.x       ) - ( oci##A->cboxes[idxA].limits.x2 + 1 ); \
                        right  = ( projection##B.x2  + 1 ) - ( oci##A->cboxes[idxA].limits.x      ); \
                        top    = ( projection##B.y       ) - ( oci##A->cboxes[idxA].limits.y2 + 1 ); \
                        bottom = ( projection##B.y2  + 1 ) - ( oci##A->cboxes[idxA].limits.y      ); \
                                                      px = left  ; minx = ABS( left   );   \
                        if ( ABS( right  ) < minx ) { px = right ; minx = ABS( right  ); } \
                                                      py = top   ; miny = ABS( top    );   \
                        if ( ABS( bottom ) < miny ) { py = bottom; miny = ABS( bottom ); } \
                    } \
                }

#if 0
                        left   =   projection##B.x        - ( oci##A->cboxes[idxA].limits.x2 + 1 ); \
                        right  = ( projection##B.x2 + 1 ) -   oci##A->cboxes[idxA].limits.x;        \
                        top    =   projection##B.y        - ( oci##A->cboxes[idxA].limits.y2 + 1 ); \
                        bottom = ( projection##B.y2 + 1 ) -   oci##A->cboxes[idxA].limits.y;        \
                        if ( ABS( left   ) < minx ) { px = left  ; minx = ABS( left   ); }   \
                        if ( ABS( right  ) < minx ) { px = right ; minx = ABS( right  ); }   \
                        if ( ABS( top    ) < miny ) { py = top   ; miny = ABS( top    ); }   \
                        if ( ABS( bottom ) < miny ) { py = bottom;                       }   \

#endif
#if 0
                        left   = ( projection##A.x       ) - ( oci##B->cboxes[idxB].limits.x2 + 1 ); \
                        right  = ( projection##A.x2  + 1 ) - ( oci##B->cboxes[idxB].limits.x      ); \
                        top    = ( projection##A.y       ) - ( oci##B->cboxes[idxB].limits.y2 + 1 ); \
                        bottom = ( projection##A.y2  + 1 ) - ( oci##B->cboxes[idxB].limits.y      ); \
                                                     px = left  ; py = 0; min = ABS( left   );   \
                        if ( ABS( right  ) < min ) { px = right ; py = 0; min = ABS( right  ); } \
                        if ( ABS( top    ) < min ) { py = top   ; px = 0; min = ABS( top    ); } \
                        if ( ABS( bottom ) < min ) { py = bottom; px = 0; min = ABS( bottom ); } \
                        left   =   projection##B.x        - ( oci##A->cboxes[idxA].limits.x2 + 1 ); \
                        right  = ( projection##B.x2 + 1 ) -   oci##A->cboxes[idxA].limits.x;        \
                        top    =   projection##B.y        - ( oci##A->cboxes[idxA].limits.y2 + 1 ); \
                        bottom = ( projection##B.y2 + 1 ) -   oci##A->cboxes[idxA].limits.y;        \
                        if ( ABS( left   ) < min ) { px = left  ; py = 0; min = ABS( left   ); }   \
                        if ( ABS( right  ) < min ) { px = right ; py = 0; min = ABS( right  ); }   \
                        if ( ABS( top    ) < min ) { py = top   ; px = 0; min = ABS( top    ); }   \
                        if ( ABS( bottom ) < min ) { py = bottom; px = 0;                      }   \

#endif

#define __CHECK_COLLISION_CIRCLE_BOX(A,B,idxA,idxB) \
                collisionB = __is_collision_box_circle( &(oci##A->cboxes[idxA].limits), oci##B->cboxes[idxB].cbox.width * oci##B->scale_x, normalized_vertices##B );

#define __CHECK_COLLISION_BOX_CIRCLE(A,B,idxA,idxB) \
                __NORMALIZE_CIRCLE(B,A,idxB) \
                __CHECK_COLLISION_CIRCLE_BOX(A,B,idxA,idxB)

#define __CHECK_COLLISION_CIRCLE_CIRCLE(A,B,idxA,idxB) \
                collision##B = __is_collision_circle_circle( oci##A->cboxes[idxA].cbox.width * oci##A->scale_x, oci##A->cboxes[idxA].vertices, oci##B->cboxes[idxB].cbox.width * oci##B->scale_x, oci##B->cboxes[idxB].vertices );

#define IS_COLLISION(A,B,idxA,idxB) \
                if ( collisionB ) { \
                    cbox_result_code[0] = oci##A->cboxes[idxA].cbox.code; \
                    cbox_result_code[1] = oci##B->cboxes[idxB].cbox.code; \
                    penetration[0] = px; \
                    penetration[1] = py; \
                    return 1; \
                }

    /**** BOX A + CIRCLE A ****/
    if ( ociA->ncboxes_box && ociA->ncboxes_circle ) {
        if ( ociB->ncboxes_box && ociB->ncboxes_circle ) { /* BOX A + CIRCLE A + BOX B + CIRCLE B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                switch ( ociA->cboxes[*idxA].cbox.shape ) {
                    case BGC_BITMAP_CB_SHAPE_BOX:
                        __NORMALIZE_BOX(A,B,*idxA)
                        for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                            collisionB = 0;
                            switch ( ociB->cboxes[*idxB].cbox.shape ) {
                                case BGC_BITMAP_CB_SHAPE_BOX:
                                    __CHECK_COLLISION_BOX_BOX(A,B,*idxA,*idxB)
                                    break;

                                case BGC_BITMAP_CB_SHAPE_CIRCLE:
                                    __CHECK_COLLISION_BOX_CIRCLE(A,B,*idxA,*idxB)
                                    break;
                            }
                            IS_COLLISION(A,B,*idxA,*idxB)
                        }
                        break;

                    case BGC_BITMAP_CB_SHAPE_CIRCLE:
                        __NORMALIZE_CIRCLE(A,B,*idxA)
                        for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                            collisionB = 0;
                            switch ( ociB->cboxes[*idxB].cbox.shape ) {
                                case BGC_BITMAP_CB_SHAPE_BOX:
                                    __CHECK_COLLISION_CIRCLE_BOX(B,A,*idxB,*idxA)
                                    break;

                                case BGC_BITMAP_CB_SHAPE_CIRCLE:
                                    __CHECK_COLLISION_CIRCLE_CIRCLE(A,B,*idxA,*idxB)
                                    break;
                            }
                            IS_COLLISION(A,B,*idxA,*idxB)
                        }
                        break;
                }
                *idxB = 0;
            }
        } else if ( ociB->ncboxes_box ) { /* BOX A + CIRCLE A + BOX B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                switch ( ociA->cboxes[*idxA].cbox.shape ) {
                    case BGC_BITMAP_CB_SHAPE_BOX:
                        __NORMALIZE_BOX(A,B,*idxA)
                        for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                            collisionB = 0;
                            __CHECK_COLLISION_BOX_BOX(A,B,*idxA,*idxB)
                            IS_COLLISION(A,B,*idxA,*idxB)
                        }
                        break;

                    case BGC_BITMAP_CB_SHAPE_CIRCLE:
                        __NORMALIZE_CIRCLE(A,B,*idxA)
                        for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                            __CHECK_COLLISION_CIRCLE_BOX(B,A,*idxB,*idxA)
                            IS_COLLISION(A,B,*idxA,*idxB)
                        }
                        break;
                }
                *idxB = 0;
            }
        } else if ( ociB->ncboxes_circle ) { /* BOX A + CIRCLE A + CIRCLE B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                switch ( ociA->cboxes[*idxA].cbox.shape ) {
                    case BGC_BITMAP_CB_SHAPE_BOX:
                        __NORMALIZE_BOX(A,B,*idxA)
                        for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                            __CHECK_COLLISION_BOX_CIRCLE(A,B,*idxA,*idxB)
                            IS_COLLISION(A,B,*idxA,*idxB)
                        }
                        break;

                    case BGC_BITMAP_CB_SHAPE_CIRCLE:
                        __NORMALIZE_CIRCLE(A,B,*idxA)
                        for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                            __CHECK_COLLISION_CIRCLE_CIRCLE(A,B,*idxA,*idxB)
                            IS_COLLISION(A,B,*idxA,*idxB)
                        }
                        break;
                }
                *idxB = 0;
            }
        }
    /**** BOX A ****/
    } else if ( ociA->ncboxes_box ) {
        if ( ociB->ncboxes_box && ociB->ncboxes_circle ) { /* BOX A + BOX B + CIRCLE B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                __NORMALIZE_BOX(A,B,*idxA)
                for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                    collisionB = 0;
                    switch ( ociB->cboxes[*idxB].cbox.shape ) {
                        case BGC_BITMAP_CB_SHAPE_BOX:
                            __CHECK_COLLISION_BOX_BOX(A,B,*idxA,*idxB)
                            break;

                        case BGC_BITMAP_CB_SHAPE_CIRCLE:
                            __CHECK_COLLISION_BOX_CIRCLE(A,B,*idxA,*idxB)
                            break;
                    }
                    IS_COLLISION(A,B,*idxA,*idxB)
                }
                *idxB = 0;
            }
        } else if ( ociB->ncboxes_box ) { /* BOX A + BOX B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                __NORMALIZE_BOX(A,B,*idxA)
                for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                    collisionB = 0;
                    __CHECK_COLLISION_BOX_BOX(A,B,*idxA,*idxB)
                    IS_COLLISION(A,B,*idxA,*idxB)
                }
                *idxB = 0;
            }
        } else if ( ociB->ncboxes_circle ) { /* BOX A + CIRCLE B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                __NORMALIZE_BOX(A,B,*idxA)
                for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                    __CHECK_COLLISION_BOX_CIRCLE(A,B,*idxA,*idxB)
                    IS_COLLISION(A,B,*idxA,*idxB)
                }
                *idxB = 0;
            }
        }
    /**** CIRCLE ****/
    } else if ( ociA->ncboxes_circle ) {
        if ( ociB->ncboxes_box && ociB->ncboxes_circle ) { /* CIRCLE A + BOX B + CIRCLE B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                __NORMALIZE_CIRCLE(A,B,*idxA)
                for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                    collisionB = 0;
                    switch ( ociB->cboxes[*idxB].cbox.shape ) {
                        case BGC_BITMAP_CB_SHAPE_BOX:
                            __CHECK_COLLISION_CIRCLE_BOX(B,A,*idxB,*idxA)
                            break;

                        case BGC_BITMAP_CB_SHAPE_CIRCLE:
                            __CHECK_COLLISION_CIRCLE_CIRCLE(A,B,*idxA,*idxB)
                            break;
                    }
                    IS_COLLISION(A,B,*idxA,*idxB)
                }
                *idxB = 0;

            }
        } else if ( ociB->ncboxes_box ) { /* CIRCLE A + BOX B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                __NORMALIZE_CIRCLE(A,B,*idxA)
                for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                    __CHECK_COLLISION_CIRCLE_BOX(B,A,*idxB,*idxA)
                    IS_COLLISION(A,B,*idxA,*idxB)
                }
                *idxB = 0;
            }
        } else if ( ociB->ncboxes_circle ) { /* CIRCLE A + CIRCLE B */
            for ( ; *idxA < ociA->ncboxes; (*idxA)++ ) {
                __NORMALIZE_CIRCLE(A,B,*idxA)
                for ( ; *idxB < ociB->ncboxes; (*idxB)++ ) {
                    __CHECK_COLLISION_CIRCLE_CIRCLE(A,B,*idxA,*idxB)
                    IS_COLLISION(A,B,*idxA,*idxB)
                }
                *idxB = 0;
            }
        }
    }
    *idxA = 0;

    return 0;
}

/* --------------------------------------------------------------------------- */

/* --------------------------------------------------------------------------- */

#define COL_CTX_END ( ( bgc_instance * ) -1 )

/* Equivale a instance_get_by_type de BGD2: context NULL = empieza, puntero = continua, -1 = fin. */
static bgc_instance * col_get_by_type( int64_t type, bgc_instance ** context ) {
    bgc_instance * i;

    if ( !context || !type ) return NULL;

    if ( !*context ) {
        i = bgc_instance_first_by_type( type );
    } else if ( *context == COL_CTX_END ) {
        return ( *context = NULL );
    } else if ( bgc_instance_exists( *context ) ) {
        i = *context;
    } else {
        return ( *context = NULL );          /* the context object died between calls */
    }

    if ( i ) {
        bgc_instance * n = bgc_instance_next_by_type( i );
        *context = n ? n : COL_CTX_END;
        return i;
    }
    return ( *context = NULL );
}

/* el contexto se guarda en el componente como entero (es un local del DCB) */
static bgc_instance * col_next( int64_t type, bgc_collider * c ) {
    bgc_instance * ctx = ( bgc_instance * ) ( intptr_t ) c->context;
    bgc_instance * i = col_get_by_type( type, &ctx );
    c->context = ( int64_t ) ( intptr_t ) ctx;
    return i;
}

static int col_candidate( bgc_instance * my, bgc_instance * ptr, int64_t ctype, int64_t render_graph ) {
    bgc_render * pr = ( bgc_render * ) ptr->render;
    return ptr != my && pr &&
           ctype == pr->ctype &&
           render_graph == pr->render_graph &&
           ( ptr->h->status & ( BGC_STATUS_RUNNING | BGC_STATUS_FROZEN ) );
}

static int64_t col_hit( bgc_collider * c, bgc_instance * ptr, const int64_t * cbox_result_code, const int64_t * penetration ) {
    c->id_scan       = ptr ? ptr->h->id : 0;
    c->collider_cbox = cbox_result_code[0];
    c->collided_id   = ptr ? ptr->h->id : -1;
    c->collided_cbox = cbox_result_code[1];
    c->penetration_x = penetration[0];
    c->penetration_y = penetration[1];
    return c->collided_id;
}

/* --------------------------------------------------------------------------- */

int64_t bgc_gfx_collision( bgc_instance * my, int64_t id ) {
    bgc_render * mr;
    bgc_collider * c;
    int64_t render_graph;
    int collision = 0;
    bgc_instance * ptr;
    __obj_col_info ociA_s, ociB_s, * ociA = &ociA_s, * ociB = &ociB_s;
    int64_t cbox_result_code[2] = { 0, 0 }, penetration[2] = { 0, 0 };
    int64_t ctype, id_scan;

    if ( !my || !( mr = ( bgc_render * ) my->render ) || !( c = ( bgc_collider * ) my->collider ) ) return 0;
    render_graph = mr->render_graph;

    memset( &ociA_s, 0, sizeof ociA_s );
    memset( &ociB_s, 0, sizeof ociB_s );

    if ( render_graph && id == -1 ) return 0; /* colision con el raton no soportada en objetos con render_graph */

    if ( !__get_proc_info( my, ociA ) ) return 0;

    /* Vertices reales */
    __calculate_shape( ociA );
    if ( ociA->ncboxes_box ) __calculate_box_limits( ociA );

    /* ---- MOUSE ---- */
    if ( id == -1 ) {
        collision = 0;
        if ( __get_mouse_info( ociB ) ) {
            if ( c->mode != 0 || ( uint64_t ) c->id_scroll >= BGC_MAX_SCROLLS ) {
                c->mode = 0;
                c->id_scan = 0;
                c->type_scan = 0;
                c->id_scroll = 0;
                c->idx_a = 0;
                c->idx_b = 0;
            }

            if ( mr->ctype == BGC_C_SCROLL ) {
                int64_t cnumber = mr->cnumber;
                uint64_t id_scroll = ( uint64_t ) c->id_scroll;
                if ( !cnumber ) cnumber = -1;

                for ( ; id_scroll < BGC_MAX_SCROLLS && !collision; id_scroll++ ) {
                    /* 64-bit shift: scroll ids go beyond 31 */
                    if ( bgc_gfx_scrolls[id_scroll].active && ( ( uint64_t ) cnumber & ( ( uint64_t ) 1 << id_scroll ) ) ) {
                        bgc_region * r = bgc_gfx_scrolls[id_scroll].region;

                        if ( ociB->x > r->x2 || ociB->y > r->y2 || ociB->x < r->x || ociB->y < r->y ) continue;

                        ociB->x += bgc_gfx_scrolls[id_scroll].posx0 - r->x;
                        ociB->y += bgc_gfx_scrolls[id_scroll].posy0 - r->y;

                        collision = __check_collision( ociA, ociB, &c->idx_a, &c->idx_b, cbox_result_code, penetration );

                        ociB->x -= bgc_gfx_scrolls[id_scroll].posx0 - r->x;
                        ociB->y -= bgc_gfx_scrolls[id_scroll].posy0 - r->y;
                    }
                }
                FREE( ociB->cboxes );
                FREE( ociA->cboxes );
                if ( collision ) {
                    c->idx_b++;
                    c->id_scroll = ( int64_t ) id_scroll;   /* solo si hay colision, como BGD2 */
                    c->collider_cbox = -1;
                    c->collided_id   = -1;
                    c->collided_cbox = cbox_result_code[1];
                    c->penetration_x = penetration[0];
                    c->penetration_y = penetration[1];
                    return 1;
                }
                return 0;
            }
            c->id_scroll = 0;
            collision = __check_collision( ociA, ociB, &c->idx_a, &c->idx_b, cbox_result_code, penetration );
            FREE( ociB->cboxes );
        }
        FREE( ociA->cboxes );
        if ( collision ) {
            c->idx_b++;
            c->collider_cbox = -1;
            c->collided_id   = -1;
            c->collided_cbox = cbox_result_code[1];
            c->penetration_x = penetration[0];
            c->penetration_y = penetration[1];
            return 1;
        }
        c->mode = -1;
        return 0;
    }

    ctype = mr->ctype;
    id_scan = c->id_scan;

    /* ---- UNA INSTANCIA ---- */
    if ( id >= BGC_FIRST_INSTANCE_ID ) {
        if ( c->mode != 1 || id_scan != id ) {
            c->mode = 1;
            c->id_scan = 0;
            c->idx_a = 0;
            c->idx_b = 0;
        }

        ptr = bgc_instance_get( id );
        if ( ptr && col_candidate( my, ptr, ctype, render_graph ) ) {
            if ( __get_proc_info( ptr, ociB ) ) {
                collision = __check_collision( ociA, ociB, &c->idx_a, &c->idx_b, cbox_result_code, penetration );
                FREE( ociB->cboxes );
                if ( collision ) {
                    c->idx_b++;
                    FREE( ociA->cboxes );
                    return col_hit( c, ptr, cbox_result_code, penetration );
                }
            }
        }
        FREE( ociA->cboxes );
        c->mode = -1;
        return 0;
    }

    /* ---- TODAS LAS INSTANCIAS ---- */
    if ( !id ) {
        ptr = bgc_instance_first();

        if ( c->mode != 2 || !id_scan ) {
            c->mode = 2;
            c->id_scan = 0;
            c->idx_a = 0;
            c->idx_b = 0;
        }

        if ( ( id_scan = c->id_scan ) ) ptr = bgc_instance_get( id_scan );

        while ( ptr ) {
            if ( col_candidate( my, ptr, ctype, render_graph ) ) {
                if ( __get_proc_info( ptr, ociB ) ) {
                    collision = __check_collision( ociA, ociB, &c->idx_a, &c->idx_b, cbox_result_code, penetration );
                    FREE( ociB->cboxes );
                    if ( collision ) {
                        c->idx_b++;
                        FREE( ociA->cboxes );
                        return col_hit( c, ptr, cbox_result_code, penetration );
                    }
                }
            }
            ptr = bgc_instance_next( ptr );
        }
        FREE( ociA->cboxes );
        c->mode = -1;
        return 0;
    }

    /* ---- POR TIPO ---- */
    if ( c->mode != 3 || c->type_scan != id ) {   /* el tipo cambio desde la ultima llamada */
        c->mode = 3;
        c->id_scan = 0;
        c->type_scan = id;
        c->context = 0;
        c->idx_a = 0;
        c->idx_b = 0;
    }

    ptr = NULL;
    if ( ( id_scan = c->id_scan ) ) ptr = bgc_instance_get( id_scan );
    if ( !ptr ) ptr = col_next( id, c );

    while ( ptr ) {
        if ( col_candidate( my, ptr, ctype, render_graph ) ) {
            if ( __get_proc_info( ptr, ociB ) ) {
                collision = __check_collision( ociA, ociB, &c->idx_a, &c->idx_b, cbox_result_code, penetration );
                FREE( ociB->cboxes );
                if ( collision ) {
                    c->idx_b++;
                    FREE( ociA->cboxes );
                    return col_hit( c, ptr, cbox_result_code, penetration );
                }
            }
        }
        ptr = col_next( id, c );
    }
    FREE( ociA->cboxes );
    c->mode = -1;
    return 0;
}

/* Reinicia el recorrido (como los valores iniciales de los locals de BGD2). */
void bgc_gfx_collision_reset( bgc_instance * my ) {
    bgc_collider * c;
    if ( !my || !( c = ( bgc_collider * ) my->collider ) ) return;
    c->mode = -1;
    c->type_scan = c->id_scan = c->id_scroll = 0;
    c->idx_a = c->idx_b = 0;
    c->context = 0;
}
