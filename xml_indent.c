/*
    Utilitaire d'indentation XML pour fichiers ODT/OpenDocument et XML
    Réutilise les bibliothèques xml.c et zip.c du projet perso

    Copyright (C) 2011-2026 Bernard SIAUD

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "include.h"
#include <string.h>
#include <libgen.h>

/* Stub pour envp_app_data : évite de dépendre de envp.c qui nécessite GTK */
char * envp_app_data()
{
    char * ch, aff[LONG];

    ch=getenv(MEM_PROG);
    if (ch==NULL)
    {
        ch=getenv(HOME);
    }
    if (ch==NULL)
    {
        ch=".";
    }
    sprintf(aff,"%s%c.perso.add",ch,SEPARATEUR);

    return g_strdup(aff);
}

static void usage(const char * prog)
{
    printf("Usage : %s <fichier.xml|fichier.odt> [fichier_sortie.xml]\n", prog);
    printf("\n");
    printf("Indente un fichier XML ou extrait et indente le content.xml d'un fichier ODT.\n");
    printf("\n");
    printf("Exemples :\n");
    printf("  %s LibO/GM/feuille_GM.odt\n", prog);
    printf("    -> crée LibO/GM/content.xml indenté\n");
    printf("  %s LibO/GM/content.xml\n", prog);
    printf("    -> crée LibO/GM/content_indente.xml\n");
    printf("  %s entrée.xml sortie.xml\n", prog);
    printf("    -> crée sortie.xml indenté\n");
}

int main(int argc, char **argv)
{
    GError *error = NULL;
    GMarkupDomNode *dom = NULL;
    char *fichier_entree = NULL;
    char *fichier_sortie = NULL;
    char *repertoire = NULL;
    char *base = NULL;
    char *point = NULL;
    int est_odt = 0;

    if (argc < 2 || argc > 3)
    {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    fichier_entree = argv[1];

    /* Détecte si c'est un fichier ODT */
    point = strrchr(fichier_entree, '.');
    if (point != NULL && strncmp(point, ".od", 3) == 0 &&
        (point[3] == 't' || point[3] == 'c' || point[3] == 'p' || point[3] == 's'))
    {
        est_odt = 1;
    }

    /* Détermine le fichier de sortie */
    if (argc == 3)
    {
        fichier_sortie = g_strdup(argv[2]);
    }
    else if (est_odt)
    {
        /* Pour un ODT, on extrait content.xml dans le même répertoire */
        repertoire = g_path_get_dirname(fichier_entree);
        fichier_sortie = g_build_path(G_DIR_SEPARATOR_S, repertoire, "content.xml", NULL);
        g_free(repertoire);
    }
    else
    {
        /* Pour un XML, on crée <nom>_indente.xml */
        base = g_strdup(fichier_entree);
        point = strrchr(base, '.');
        if (point != NULL)
        {
            *point = '\0';
        }
        fichier_sortie = g_strconcat(base, "_indente.xml", NULL);
        g_free(base);
    }

    printf("Lecture de %s...\n", fichier_entree);

    /* Parse le fichier XML ou ODT */
    dom = g_markup_dom_new(fichier_entree, &error);
    if (dom == NULL)
    {
        fprintf(stderr, "Erreur lors de la lecture de %s : %s\n",
                fichier_entree,
                error != NULL ? error->message : "erreur inconnue");
        if (error != NULL)
        {
            g_error_free(error);
        }
        g_free(fichier_sortie);
        return EXIT_FAILURE;
    }

    printf("Écriture de %s...\n", fichier_sortie);

    /* Écrit le XML indenté (PRESENTATION est défini dans makefile.xml) */
    enregistre_xml(fichier_sortie, dom);

    printf("Terminé.\n");

    /* Libère la mémoire */
    g_markup_dom_free(dom);
    g_free(fichier_sortie);

    return EXIT_SUCCESS;
}
