# 4. Makefile — Architecture détaillée

## Vue d'ensemble

Le Makefile est organisé en 7 blocs logiques :
Makefile
├── TOOLCHAIN      → outils de compilation
├── PROJECT        → nom et mode de build
├── DIRECTORIES    → chemins sources et build
├── SOURCES        → découverte automatique des fichiers
├── OBJECTS        → transformation sources → objets
├── FLAGS          → options compilateur et linker
└── RULES          → règles de build et utilitaires

## Bloc 1 — Toolchain

```makefile
CC      = arm-none-eabi-gcc              # Compilateur C
AS      = arm-none-eabi-gcc -x assembler-with-cpp  # Assembleur
LD      = arm-none-eabi-gcc              # Linker (via gcc)
OBJCOPY = arm-none-eabi-objcopy          # Conversion ELF→HEX
SIZE    = arm-none-eabi-size             # Stats mémoire
RM      = rm -rf
MKDIR   = mkdir -p
```

> On utilise `arm-none-eabi-gcc` comme linker (pas `ld` directement)
> car gcc gère automatiquement les options spécifiques à l'architecture.

## Bloc 2 — Project

```makefile
TARGET  = led_blink     # Nom du firmware généré
BUILD   ?= release      # Mode par défaut (surchargeable)
```

Le `?=` permet de surcharger depuis la ligne de commande :
```bash
make BUILD=debug
```

## Bloc 3 — Directories

```makefile
SRC_DIR  = src
INC_DIR  = include
LNK_DIR  = linker
OBJ_DIR  = build/obj
BIN_DIR  = build/bin
```

## Bloc 4 — Sources (découverte automatique)

```makefile
C_SRCS   = $(wildcard $(SRC_DIR)/*.c)   # tous les .c dans src/
ASM_SRCS = $(wildcard $(SRC_DIR)/*.s)   # tous les .s dans src/
```

`wildcard` scanne le répertoire et retourne la liste des fichiers.
Ajouter un nouveau fichier `.c` dans `src/` suffit — pas besoin
de modifier le Makefile.

## Bloc 5 — Objects (transformation automatique)

```makefile
# src/gpio.c → build/obj/gpio.o
C_OBJS   = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(C_SRCS))

# src/startup_stm32f407.s → build/obj/startup_stm32f407.o
ASM_OBJS = $(patsubst $(SRC_DIR)/%.s, $(OBJ_DIR)/%.o, $(ASM_SRCS))

OBJS     = $(C_OBJS) $(ASM_OBJS)

# Fichiers de dépendances auto-générés (.d)
DEPS     = $(OBJS:.o=.d)
```

`patsubst` effectue une substitution de pattern :
- `%` capture le stem (nom sans extension)
- `$(SRC_DIR)/%.c` → `$(OBJ_DIR)/%.o`

## Bloc 6 — Flags

### Flags CPU/Architecture

```makefile
CPU   = -mcpu=cortex-m4     # Processeur cible
FLOAT = -mfloat-abi=soft    # ABI flottant (soft = sans FPU)
ARCH  = $(CPU) $(FLOAT) -mthumb  # Jeu d'instructions Thumb-2
```

> **Pourquoi `-mfloat-abi=soft` ?**
> Le Cortex-M4 a un FPU matériel mais il doit être activé
> explicitement dans le startup. En bare-metal sans init FPU,
> utiliser `hard` provoque un UsageFault.

### Flags compilateur

```makefile
CFLAGS  = $(ARCH)
CFLAGS += -Wall -Wextra          # Tous les warnings
CFLAGS += -fdata-sections        # Une section par variable
CFLAGS += -ffunction-sections    # Une section par fonction
CFLAGS += -MMD -MP               # Génération auto des .d
CFLAGS += -I$(INC_DIR)           # Chemin des headers
CFLAGS += -DSTM32F407xx          # Macro de définition cible
CFLAGS += -O2                    # Optimisation release
```

> **`-fdata-sections` + `-ffunction-sections`** combinés avec
> `--gc-sections` dans LDFLAGS permet au linker d'éliminer
> le code et les données non utilisés → firmware plus petit.

> **`-MMD -MP`** génère automatiquement les fichiers `.d`
> contenant les dépendances de chaque fichier source. Si un
> header `.h` est modifié, tous les `.c` qui l'incluent
> sont recompilés automatiquement.

### Mode debug vs release

```makefile
ifeq ($(BUILD), debug)
    CFLAGS += -g3 -O0 -DDEBUG    # Symboles debug, sans optim
    $(info [INFO] Build mode : DEBUG)
else
    CFLAGS += -O2                 # Optimisation niveau 2
    $(info [INFO] Build mode : RELEASE)
endif
```

### Flags linker

```makefile
LDFLAGS  = $(ARCH)
LDFLAGS += -T$(LNK_DIR)/STM32F407VGTx.ld  # Script de linkage
LDFLAGS += -Wl,--gc-sections               # Éliminer code mort
LDFLAGS += -Wl,-Map=$(BIN_DIR)/$(TARGET).map  # Générer map file
LDFLAGS += -nostdlib                       # Pas de libc standard
```

## Bloc 7 — Rules

### Graphe de dépendances
make all
│
▼
led_blink.hex
│
▼
led_blink.elf ←── main.o
│          ←── gpio.o
│          ←── startup_stm32f407.o
│
▼
led_blink.hex (via objcopy)

### Règle principale

```makefile
all: $(BIN_DIR)/$(TARGET).hex
	@$(SIZE) $(BIN_DIR)/$(TARGET).elf
```

### ELF → HEX

```makefile
$(BIN_DIR)/$(TARGET).hex: $(BIN_DIR)/$(TARGET).elf
	@echo "[HEX]  $@"
	@$(OBJCOPY) -O ihex $< $@
```

`$@` = target = `build/bin/led_blink.hex`
`$<` = première dépendance = `build/bin/led_blink.elf`

### Linkage → ELF

```makefile
$(BIN_DIR)/$(TARGET).elf: $(OBJS) | $(BIN_DIR)
	@echo "[LD]   $@"
	@$(LD) $(LDFLAGS) $^ -o $@
```

`$^` = toutes les dépendances = tous les .o
`| $(BIN_DIR)` = ordre de prérequis (créer le dossier d'abord)

### Compilation C (pattern rule)

```makefile
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "[CC]   $<"
	@$(CC) $(CFLAGS) -c $< -o $@
```

### Compilation assembleur (pattern rule)

```makefile
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.s | $(OBJ_DIR)
	@echo "[AS]   $<"
	@$(AS) $(CFLAGS) -c $< -o $@
```

### Création automatique des répertoires

```makefile
$(OBJ_DIR):
	@$(MKDIR) $@

$(BIN_DIR):
	@$(MKDIR) $@
```

### Inclusion des dépendances auto-générées

```makefile
-include $(DEPS)
```

Le `-` devant `include` évite une erreur si les `.d` n'existent
pas encore (premier build).

### Targets utilitaires

```makefile
.PHONY: all clean flash size help

clean:
	@$(RM) build/

flash: $(BIN_DIR)/$(TARGET).hex
	openocd -f interface/stlink.cfg \
	        -f target/stm32f4x.cfg \
	        -c "program $(BIN_DIR)/$(TARGET).hex verify reset exit"

size: $(BIN_DIR)/$(TARGET).elf
	@$(SIZE) $

help:
	@echo "make              → build release"
	@echo "make BUILD=debug  → build debug"
	@echo "make clean        → clean build/"
	@echo "make flash        → flash via OpenOCD"
	@echo "make size         → memory usage"
```

> **`.PHONY`** déclare les targets qui ne sont pas des fichiers.
> Sans ça, si un fichier nommé `clean` existait, Make ne
> l'exécuterait pas.

## Variables automatiques Make

| Variable | Signification | Exemple |
|----------|--------------|---------|
| `$@` | Nom de la target | `build/bin/led_blink.elf` |
| `$<` | Première dépendance | `src/main.c` |
| `$^` | Toutes les dépendances | `main.o gpio.o startup.o` |
| `$*` | Stem (sans extension) | `main` |
