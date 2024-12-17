#!/bin/bash

# OBJECTIF :
#
# Réaliser une campagne expérimentale sur une collection des instances.

# PARAMÈTRES DU SCRIPT :
#
# $1 nom du répertoire contenant la collection des instances
# $2 nom du fichier avec les résultats


# GESTION DE PARAMÈTRES
#
# Testez si le nombre de paramètres est correct et affichez un message dans
# le cas contraire.
# Assurez vous que le premier paramètre correspond bien à un répertoire.
# TODO

if [ $# -ne 2 ]; then
    echo "Erreur : le nombre de paramètre entrés est incorrect">&2
    exit 1
fi

if ! test -d "$1"; then
    echo "Erreur : le deuxième paramètre doit correspondre à un répertoire">&1
    exit 1
fi

# Affectation des paramètres aux variables.

instance_dir=$1
out_filename=$2



# EXÉCUTION DE L'EXPÉRIENCE
#
# Pour toutes les instances de la collection, exécutez le programme "./expe".
# Il faut choisir comme sommet de depart le premier sommet du graphe
# (2eme ligne de chaque fichier).
# Pour chaque exécution, vous devez écrire une ligne dans le fichier
# $out_filename avec 6 colonnes :
# Colonne 1 : nombre des sommets du graphe
# Colonne 2 : paramètre concernant la densité du graphe
# Colonne 3 : numéro de l'instance avec ces paramètres
# Colonnes 4-5 : résultats obtenus par l'exécution du programme "./expe"
# Les colonnes sont séparées par une espace.
for instance in "$instance_dir"/*; do
  nom_instance=$(basename "$instance")
  if [[ "$nom_instance" =~ ^([0-9]+)_([0-9]+)_([0-9]+)$ ]]; then
    nb_segments="${BASH_REMATCH[1]}"
    range="${BASH_REMATCH[2]}"
    num_instance="${BASH_REMATCH[3]}"
    tps_glouton_BentleyOttmann=$(./expe "$instance_dir/$nom_instance")
    echo "$nb_segments $range $num_instance $tps_glouton_BentleyOttmann" >> "$out_filename"
  fi
done


