#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SIMULADOR="$ROOT/simulador"

if [[ ! -x "$SIMULADOR" ]]; then
    echo "ERRO: Compile o simulador primeiro."
    exit 1
fi

if ! command -v sqlite3 >/dev/null; then
    echo "ERRO: sqlite3 nao encontrado."
    exit 1
fi

TEMP="$(mktemp -d)"

trap 'rm -rf -- "$TEMP"' EXIT

cd "$TEMP"

echo "========================================"
echo "TESTES DE INTEGRACAO DA PERSISTENCIA"
echo "========================================"

# ----------------------------------------
# TESTE TXT
# ----------------------------------------

printf '1\n1\n\n\n\nl\n\nq\n' |
    "$SIMULADOR" > txt.log 2>&1

TXT="data/simulacoes/simulacao_1"

for arquivo in animais vegetais presets eventos; do

    if [[ ! -s "$TXT/$arquivo.txt" ]]; then
        echo "[ERRO] Arquivo $arquivo.txt ausente ou vazio"
        exit 1
    fi

done

grep -q "Inicio da simulacao" "$TXT/eventos.txt"
grep -q "Encerramento:" "$TXT/eventos.txt"

grep -q "HISTORICO DE EVENTOS" txt.log
grep -q "Simulacao finalizada com sucesso" txt.log

echo "[OK] Execucao completa em TXT"
echo "[OK] Arquivos TXT gerados"
echo "[OK] Eventos TXT persistidos"
echo "[OK] Consulta de logs TXT"

# ----------------------------------------
# TESTE SQLITE
# ----------------------------------------

printf '2\n1\n\n\n\nl\n\nq\n' |
    "$SIMULADOR" > sql.log 2>&1

DB="data/simulacoes/simulacao_2/simulacao.db"

if [[ ! -s "$DB" ]]; then
    echo "[ERRO] Banco SQLite nao encontrado"
    exit 1
fi

echo "[OK] Banco SQLite criado"

for tabela in animais vegetais presets eventos; do

    quantidade="$(sqlite3 "$DB" \
        "SELECT COUNT(*) FROM sqlite_master
         WHERE type='table' AND name='$tabela';")"

    if [[ "$quantidade" != "1" ]]; then
        echo "[ERRO] Tabela $tabela nao encontrada"
        exit 1
    fi

    echo "[OK] Tabela $tabela"

done

PRESETS="$(sqlite3 "$DB" \
    'SELECT COUNT(*) FROM presets;')"

EVENTOS="$(sqlite3 "$DB" \
    'SELECT COUNT(*) FROM eventos;')"

ANIMAIS="$(sqlite3 "$DB" \
    'SELECT COUNT(*) FROM animais;')"

VEGETAIS="$(sqlite3 "$DB" \
    'SELECT COUNT(*) FROM vegetais;')"

[[ "$PRESETS" -eq 1 ]]
[[ "$EVENTOS" -ge 2 ]]
[[ "$((ANIMAIS + VEGETAIS))" -gt 0 ]]

echo "[OK] Preset persistido"
echo "[OK] Eventos persistidos"
echo "[OK] Populacao persistida"

INTEGRIDADE="$(sqlite3 "$DB" \
    'PRAGMA integrity_check;')"

[[ "$INTEGRIDADE" == "ok" ]]

echo "[OK] Integridade do banco SQLite"

grep -q "HISTORICO DE EVENTOS" sql.log
grep -q "Simulacao finalizada com sucesso" sql.log

echo "[OK] Consulta de logs SQLite"
echo "[OK] Execucao completa em SQLite"

echo
echo "REGISTROS SQLITE"
echo "Animais: $ANIMAIS"
echo "Vegetais: $VEGETAIS"
echo "Presets: $PRESETS"
echo "Eventos: $EVENTOS"

echo
echo "========================================"
echo "TODOS OS TESTES PASSARAM"
echo "========================================"
