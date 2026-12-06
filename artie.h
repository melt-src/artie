/* ============================ | --------------- | ============================
 *
 * Artie
 *
 * Artie is a diet management system written in C. This file provides the
 * prototipes of structured data and functions implementing its features.
 *
 * ============================ | --------------- | ========================== */

#ifndef ARTIE_H
#define ARTIE_H

#include <sqlite3.h>
#include "chopdat/chopdat.h"
#include "dvector/dvector.h"

typedef struct artie_ingredient artie_ingredient;
typedef struct artie_meal artie_meal;
typedef struct artie_plan artie_plan;

typedef enum artie_mode
{
    ARTIE_UPDATE_INGREDIENT = 0,
    ARTIE_UPDATE_MEAL,
    ARTIE_UPDATE_PLAN
} artie_mode;

typedef enum artie_error
{
    ARTIE_NOERR = 0,
    ARTIE_INVEXT,
    ARTIE_BAD_CONV
} artie_error;

typedef enum artie_ing_cat
{
    ARTIE_ING_NC = -1,
    ARTIE_ING_CARB,
    ARTIE_ING_PROT,
    ARTIE_ING_FAT
} artie_ing_cat;

typedef enum artie_meal_cat
{
    ARTIE_MEAL_NC = -1,
    ARTIE_MEAL_FULL,
    ARTIE_MEAL_SNACK
} artie_meal_cat;

typedef enum artie_dow
{
    MON = 0,
    TUE,
    WED,
    THU,
    FRI,
    SAT,
    SUN
} artie_dow;

artie_ingredient *artie_ing_create(char *, artie_ing_cat, double*, size_t);
void artie_ing_destroy(artie_ingredient *);
char *artie_ing_getname(artie_ingredient *);
artie_ing_cat artie_ing_getcat(artie_ingredient *);
double *artie_ing_getmacro(artie_ingredient *);
size_t artie_ing_getkcal(artie_ingredient *);
artie_error artie_tok_to_ing(chopdat_csv_table *, dvector *);

artie_meal *artie_meal_create(void);
void artie_meal_destroy(artie_meal *);

artie_plan *artie_plan_create(void);
void artie_plan_destroy(artie_plan *);

artie_error artie_update_ingredients(sqlite3 *, artie_ingredient *);

#endif /* ARTIE_H */

/* artie.h ends here */
