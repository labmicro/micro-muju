#!/usr/bin/env bash
# Instalación de herramientas para desarrollo con la placa edu-unt-rv (RISC-V).
# Ejecutar dentro de WSL/Ubuntu: bash scripts/installMicro.sh

set -euo pipefail

echo "==> Actualizando índice de paquetes..."
sudo apt-get update

echo "==> Instalando herramientas base..."
sudo apt-get install -y git curl build-essential ca-certificates

if ! command -v node >/dev/null 2>&1; then
    echo "==> Instalando Node.js y npm (requeridos por xpm)..."
    sudo apt-get install -y nodejs npm
fi

if ! command -v xpm >/dev/null 2>&1; then
    echo "==> Instalando xpm..."
    sudo npm install -g --unsafe-perm xpm@latest
fi

echo "==> Instalando GNU RISC-V Embedded Toolchain (xPack)..."
xpm install --global @xpack-dev-tools/riscv-none-elf-gcc@14.2.0-3.1

echo "==> Instalando OpenOCD (xPack)..."
xpm install --global @xpack-dev-tools/openocd@0.12.0-6.1

echo ""
echo "Instalación completada."
echo "Toolchain: ~/.local/xPacks/@xpack-dev-tools/riscv-none-elf-gcc/14.2.0-3.1/.content/bin/"
echo "OpenOCD:   ~/.local/xPacks/@xpack-dev-tools/openocd/0.12.0-6.1/.content/bin/"
