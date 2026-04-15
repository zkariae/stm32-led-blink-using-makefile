# 17. GitLab CI/CD — Pipeline automatique

## Qu'est-ce que CI/CD ?
CI = Continuous Integration  → compiler + tester automatiquement à chaque push
CD = Continuous Deployment   → déployer automatiquement

## Comment ça fonctionne
git push
│
▼
GitLab détecte .gitlab-ci.yml
│
▼
Lance un Runner (machine virtuelle Ubuntu)
│
▼
Stage 1 : build
├── build:release → make clean && make
└── build:debug   → make clean && make BUILD=debug
│
▼
Stage 2 : quality
├── cppcheck      → make cppcheck
└── format:check  → make format-check
│
▼
✅ Succès → artifacts disponibles
❌ Échec  → notification + blocage MR

## Structure du pipeline

### Stages

| Stage | Job | Description |
|-------|-----|-------------|
| build | build:release | Compiler en mode RELEASE |
| build | build:debug | Compiler en mode DEBUG |
| quality | cppcheck | Analyse statique |
| quality | format:check | Vérifier le formatage |

### Artifacts

Les fichiers générés sont conservés **1 semaine** :
build/bin/led_blink.elf   ← binaire ELF (debug)
build/bin/led_blink.hex   ← binaire HEX (flash)
build/cppcheck.log        ← rapport cppcheck

## Fichier .gitlab-ci.yml

```yaml
image: ubuntu:22.04

stages:
  - build
  - quality

build:release:
  stage: build
  before_script:
    - apt-get install -y gcc-arm-none-eabi make
  script:
    - make clean && make

cppcheck:
  stage: quality
  before_script:
    - apt-get install -y cppcheck
  script:
    - make cppcheck

format:check:
  stage: quality
  before_script:
    - apt-get install -y clang-format
  script:
    - make format-check
```

## Voir les résultats sur GitLab
Votre projet → CI/CD → Pipelines

✅ passed   → tout est OK
❌ failed   → un job a échoué
⏳ running  → pipeline en cours
⏸ pending  → en attente d'un runner

## Bénéfices en équipe

| Sans CI/CD | Avec CI/CD |
|------------|------------|
| Build manuel à chaque commit | Build automatique |
| Bugs découverts tard | Bugs détectés immédiatement |
| Format incohérent | Format vérifié automatiquement |
| "Ça marche sur ma machine" | Environnement standardisé |
| MR avec code cassé | MR bloquée si build échoue |

## Workflow recommandé

```bash
# 1. Développer sur feature branch
git checkout -b feature/xxx

# 2. Vérifier localement avant push
make clean && make          # build
make cppcheck               # analyse statique
make format-check           # vérifier format

# 3. Push → pipeline démarre automatiquement
git push

# 4. Vérifier le pipeline sur GitLab
# CI/CD → Pipelines → voir les jobs

# 5. Si pipeline ✅ → créer MR
# Si pipeline ❌ → corriger et repusher
```
