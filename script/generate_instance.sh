#!/bin/bash

# OBJECTIF :
#
# Créer un fichier contenant une nouvelle instance du problème,
# c'est-à-dire un ensemble de segments, générée aléatoirement.

# PARAMÈTRES DU SCRIPT :
#
# $1 nom du fichier à créer
# $2 nombre des segments de l'instance
# $3 paramètre utilisé pour définir le spectre des valeurs pour les abscisses et les ordonnées.
#    Il prend des valeurs dans l'intervalle [100,10000]. Alors, les valeurs des abscisses et
#    des ordonnées seront des entiers tirés aléatoirement sur l'intervalle [1, $3].


# FONCTION getNormalDistributionSample
#
# Génère de façon aléatoire un entier dans l'intervalle [min,max]
# selon la distribution normale.
#
# PARAMÈTRES : deux entiers correspondants aux limites de l'intervalle.

getNormalDistributionSample () {
	min=$1
	max=$2
	echo $(( min + (RANDOM % (max-min+1)) ))
}


# GESTION DE PARAMÈTRES
#
# Si :
# - le nombre de paramètres n'est pas correct, ou
# - le fichier indiqué par le paramètre $1 existe déjà, ou
# - le paramètre $3 n'est pas une valeur entière dans l'intervalle [100,10000],
# alors affichez un message d'erreur et arrêtez l'exécution du script.
# S'il n'y a pas d'erreur, affectez les paramètres aux variables globales
# (filename, n, range).

if [ $# -ne 3 ]; then
    echo "Erreur : nombre de paramètre incorrect" >&2
    exit 1

elif [ -f "$1" ]; then
    echo "Erreur : le fichier entré en paramètre existe déjà" >&2
    exit 1


elif [ "$(echo "$3" == "$3/1" | bc )" -ne 1 ]; then
    echo "Erreur : le troisième paramètre doit être un entier" >&2
    exit 1

elif [ "$3" -lt 100 ] || [ "$3" -gt 10000  ]; then
    echo "Erreur : le troisième paramètre doit se trouver dans l'intervalle [100;10000]" >&2
    exit 1
fi
filename=$1
n=$2
range=$3

# GÉNÉRATION DES SEGMENTS
#
# Dans la suite, cherchez et utilisez la commande "seq".
#
# Créez n segments (paramètre 2 du script). Chaque segment est composé par deux
# points. Écrivez les segments dans le fichier filename (paramètre 1 du script)
# en respectant le format présenté au cours.
#
# Pour créer un point, il faut utiliser la fonction getNormalDistributionSample
# et générer de façon aléatoire deux valeurs entières dans l'intervalle
# [1,range], qui correspondent à son abscisse et à son ordonnée,
# respectivement.
#
# Indication : chaque point créé doit être ajouté dans le tableau Points défini
# ci-dessous. Utilisez le format "abscisse/1,ordonnée/1" (conforme aussi au
# format du fichier à créer) pour stocker le point au tableau Points.
#
# Attention ! Si le point existe déjà dans le tableau, vous devez créer un
# nouveau point. Cela est répété autant de fois que besoin.
#
# Attention ! Si le segment créé est parallèle à l'axe des ordonnées, vous
# devez créer un nouveau segment. Cela est répété autant de fois que besoin.


points=("")


tableau_point_contient() {
  local pointCherche=$1
  local trouve=0

  for i in $(seq 0 "${#points[@]}"); do
    if [ "${points[$i]}" == "$pointCherche" ]; then
      return 0
    fi
  done

  return 1
}

segment_aligne_avec_axe_ordonee() {

  local segmentAnalysee=$1

  IFS=" " read -r point1 point2 <<< "$segmentAnalysee"

  IFS="," read -r x1 y1 <<< "$point1"

  IFS="," read -r x2 y2 <<< "$point2"

  if [ "$x1" == "$x2" ]; then
    return 0
  fi

  return 1

}


for seg in $(seq 1 "$n"); do

  segmentEstCorrecte=0
  while [ "$segmentEstCorrecte" -eq 0 ]; do
    pointCree1=""
    pointCree2=""
    pointEstCorrecte=0
    while [ "$pointEstCorrecte" -eq 0 ]; do
      pointCree1=$(printf "%d/1,%d/1" "$(getNormalDistributionSample 1 range)" "$(getNormalDistributionSample 1 range)")
      if tableau_point_contient "$pointCree1"; then
          continue
      fi

      pointCree2=$(printf "%d/1,%d/1\n" "$(getNormalDistributionSample 1 range)" "$(getNormalDistributionSample 1 range)")

    if tableau_point_contient "$pointCree2"; then
        continue
    fi

     pointEstCorrecte=1
    done

    segmentCree=$(printf "%s %s" "$pointCree1" "$pointCree2")

      if ! segment_aligne_avec_axe_ordonee "$segmentCree"; then

        points[(seg-1)*2]="$pointCree1"
        points[(seg-1)*2+1]="$pointCree2"
        segmentEstCorrecte=1
        echo "$segmentCree" >> "$filename"

      fi

  done
done
