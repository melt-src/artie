/* artie.c */

#include <stdlib.h>
#include <time.h>

#include "dvector/dvector.h"
#include "artie.h"

struct artie_ingredient
{
    char *name;
    artie_ing_cat category;
    double *macro_proportions;
    size_t calories;
};

struct artie_meal
{
    char *name;
    artie_meal_cat category;
    dvector *ingredients;
};

struct artie_plan
{
    artie_dow dow;
    time_t dom;
    artie_meal meal;
};

artie_ingredient *artie_ing_create(char *n, artie_ing_cat c, double *m, size_t k)
{
    artie_ingredient *i = malloc(sizeof(*i));

    if (!i) return NULL;

    i->name = n;
    i->category = c;
    i->macro_proportions = m;
    i->calories = k;

    return i;
}

void artie_ing_destroy(artie_ingredient *i)
{
    if (!i || !i->macro_proportions) return;
    free(i->macro_proportions);
    free(i);
}

char *artie_ing_getname(artie_ingredient *i)
{
    if (!i) return NULL;
    return i->name;
}

artie_ing_cat artie_ing_getcat(artie_ingredient *i)
{
    if (!i) return ARTIE_ING_NC;
    return i->category;
}

double *artie_ing_getmacro(artie_ingredient *i)
{
    if (!i) return NULL;
    return i->macro_proportions;
}

size_t artie_ing_getkcal(artie_ingredient *i) {
    if (!i) return 0;
    return i->calories;
}

artie_error artie_tok_to_ing(chopdat_csv_table *t, dvector *v)
{
    if (!t) return ARTIE_BAD_CONV;

    size_t ncols = chopdat_csv_table_ncols(t);
    size_t nrows = chopdat_csv_table_nrows(t);
    char n[256];

    for (size_t i = 0; i < nrows; i++) {
        size_t offset = ncols * i;
        chopdat_token *tn = chopdat_csv_table_spit_token(t, offset);
        int outn = chopdat_token_copy(tn, n);

        if (outn > 0) return ARTIE_BAD_CONV;

        offset++;
        chopdat_token *tc = chopdat_csv_table_spit_token(t, offset);
        long c;
        int outc = chopdat_token_to_long(tc, &c);

        if (outc > 0) return ARTIE_BAD_CONV;

        offset++;
        chopdat_token *tm = chopdat_csv_table_spit_token(t, offset);
        double m;
        int outm = chopdat_token_to_double(tm, &m);

        if (outm > 0) return ARTIE_BAD_CONV;

        offset++;
        chopdat_token *tk = chopdat_csv_table_spit_token(t, offset);
        long k;
        int outk = chopdat_token_to_long(tk, &k);

        if (outk > 0) return ARTIE_BAD_CONV;

        artie_ingredient *ing = artie_ing_create(n, c, &m, k);

        if (!ing) return ARTIE_BAD_CONV;

        int outa = dvector_append(v, ing);

        if (outa > 0) return ARTIE_BAD_CONV;
    }

    return ARTIE_NOERR;
}

/* artie.c ends here */
