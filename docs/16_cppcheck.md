# 16. Cppcheck — Analyse statique du code

## Qu'est-ce que l'analyse statique ?

L'analyse statique consiste à analyser le code source **sans l'exécuter**
pour détecter des bugs, des erreurs de style, des variables non utilisées,
des fuites mémoire potentielles, etc.
Code source → cppcheck → Rapport de bugs
(sans compilation, sans exécution)

## Pourquoi cppcheck en embedded ?

| Problème détecté | Description |
|------------------|-------------|
| Variable inutilisée | Mémoire RAM gaspillée |
| Portée variable trop large | Code moins lisible |
| Pointeur NULL | Crash potentiel |
| Buffer overflow | Corruption mémoire |
| Division par zéro | Fault CPU |
| Condition toujours vraie/fausse | Bug logique |

## Installation

```bash
sudo apt install cppcheck -y
cppcheck --version
# Cppcheck 2.7
```

## Utilisation

```bash
# Analyse complète du projet
cppcheck --enable=all --inconclusive \
          --suppress=missingIncludeSystem \
          --suppress=unusedFunction \
          -I include/ \
          src/

# Via Makefile
make cppcheck
```

## Options importantes

| Option | Description |
|--------|-------------|
| `--enable=all` | Activer tous les contrôles |
| `--inconclusive` | Inclure les avertissements douteux |
| `--suppress=missingIncludeSystem` | Ignorer les includes système |
| `--suppress=unusedFunction` | Ignorer les fonctions non appelées (IRQ handlers) |
| `-I include/` | Chemin des fichiers header |

## Niveaux de sévérité

| Niveau | Description |
|--------|-------------|
| `error` | Bug certain — à corriger immédiatement |
| `warning` | Bug probable — à corriger |
| `style` | Problème de style — à améliorer |
| `performance` | Code sous-optimal |
| `information` | Information générale |

## Bugs trouvés et corrigés dans notre projet

### Bug 1 — Variable delay mal scoped (main.c)

**Avant :**
```c
int main(void)
{
    uint32_t delay = 500;  /* initialisée ici mais recalculée dans while */
    while (1)
    {
        delay = 500 / led_speed;  /* écrase la valeur initiale */
    }
}
```

**Rapport cppcheck :**
src/main.c:19: style: The scope of the variable 'delay' can be reduced.
src/main.c:19: style: Variable 'delay' is assigned a value that is never used.

**Après :**
```c
int main(void)
{
    while (1)
    {
        uint32_t delay = 500 / led_speed;  /* déclarée là où elle est utilisée */
    }
}
```

## Résultat final — 0 avertissements
[CPPCHECK] Analysing source files...
Checking src/button.c ... 1/6 files checked
Checking src/gpio.c   ... 2/6 files checked
Checking src/main.c   ... 3/6 files checked
Checking src/system_stm32f4xx.c ... 4/6 files checked
Checking src/systick.c ... 5/6 files checked
Checking src/uart.c   ... 6/6 files checked
[CPPCHECK] Done → build/cppcheck.log ✅

## Intégration dans le workflow

```bash
# Avant chaque commit
make cppcheck   # vérifier qu'il n'y a pas de nouveaux bugs
make format     # formater le code
make clean && make  # compiler
make flash      # flasher
```
