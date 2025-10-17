# PROJET : Format de compression d’image numérique 2024/2025 PGM QuadTree Compression

## Description
QTC est un format de compretion par tas quaternaire. 
Cette implémentation permet de compresser des fichier pgm (au format p2 uniquement) vers le format qtc et de décompressé inversement.\
La compression par tas peut être inéfficace. Il existe une option (`-a`) qui permet de dégrader l'image pour avoir plus d'  uniformité et ainsi d'augmenter la compression.\
On peut voir le taux de compression en ouvrant le fichier qtc.\
On peut également aubserver les blocs uniformes d'une image en éditant une grille de segmentation (`-g`).\
Les répertoirs `PGM` et `QTC` contiennent des exemples de résultats.\

## Compilation : 

* Pour compiler la lib
	`$make libqtc`
* Pour compiler codec
	`$make prog`
* Pour nettoyer les fichiers objets
	`$make clean`
* Pour nettoyer les fichiers objets la lib et l'executable
	`$make cleanall`

## Utilisation 
Encode un fichier pgm ou bien décode un fichier qtc. Les Flags sont les suivants : 
```
		-c
			active l'encodeur
		-u
			active le décodeur
		-i FILE 
			Prend FILE en fichier de lecture
		-o FILE_out 
			Prend FILE_out en fichier d'ecrture. FILE_out = {QTC|PGM}/out.{pgm|qtc} par défaut
		-g 
			Edite une grille de segmentation dans 'FILE_out'_g.pgm
		-a REEL
			Le coefficient multiplicateur du filtrage est REEL. Par défaut il n'y a pas de filtrage, donc REEL <= 1
		-v
			Active le mode verbeux
		-h
			Affiche cette aide

	exit status : 
		0 : OK
		1 : erreur dans l'execution de codec
		2 : erreur en ligne de commande
```

## Exemples d'utilisations : 

L'usage veut : `$./bin/codec -{c|u} -i fichier [OPTION]` \
Cette forme est la forme minimale.
L'ordre des arguments n'a pas d'importance.

`$./bin/codec -u -g -o PGM/boat.512.pgm -i QTC.lossless/boat.512.qtc -v` \
Décode *QTC.lossless/boat.qtc* dans *PGM/boat.512.pgm*, 
édite la grille de segmentation dans *PGM/boat.512_g.pgm*, 
avec le mode verbeux activé.

`$./bin/codec -c -g -i PGM_files/boat.512.pgm -o QTC/boat.qtc -a 1.6 -v` \
Encode *PGM_files/boat.512.pgm* dans *QTC/boat.qtc*, 
avec un filtrage de 1.6, 
édite la grille de segmentation dans *QTC/boat.qtc*, 
avec le mode verbeux activé.

`$./bin/codec -h` \
Affiche une aide.

`$./bin/codec -c -i PGM_files/boat.512.pgm` \ 
Encode *PGM_files/boat.512.pgm* dans *QTC/out.qtc*.


- Arborescence du dossier :
```
CodecQTC/ 
	bin/ 		: contient l'executable codec
	includes/ 	: contient toutes les en-têtes du projets (sauf celle de la lib : qtc.h
	lib/
	    include/	: contient l'en-tête de la lib : qtc.h
	    lib/	: contient la lib : libqtc.so
	obj/		: tous les fichiers objets vont dans ce répertoire
	src/
	    libsrc/	: toutes les sources qui permettent d'obtenir la lib
	    progsrc/	: les sources qui permettent de créer un executable codec. Il n'y a qu'un fichier source : main
	PGM/
	QTC/
	makefile
	makelib
	makeprog
	README.md
```	
	    
- Les modules sont les suivants : 
	bitstream  
	codec 
	compression  
	filtrage 
	gestion 
	pixmap  
	qtree  
	segmentation

Ils sont tous constitués d'un fichié d'en-tête et d'un fichier source.





