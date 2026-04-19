#!/bin/bash
# ============================================================
#  setup.sh  –  Build & Run Mini PayPal Web
#  Usage: chmod +x setup.sh && ./setup.sh
# ============================================================

set -e  # Exit on first error

PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
CGI_DIR="$PROJECT_DIR/cgi-bin"
DATA_DIR="$CGI_DIR/data"
HEADER="$PROJECT_DIR/paypal.h"

echo ""
echo "╔══════════════════════════════════════════╗"
echo "║     Mini PayPal Web  –  Build Script     ║"
echo "╚══════════════════════════════════════════╝"
echo ""

# ── 1. Check for g++ ──────────────────────────────────────
if ! command -v g++ &>/dev/null; then
  echo "❌  g++ not found. Install with:"
  echo "    sudo apt install g++   (Ubuntu/Debian)"
  echo "    brew install gcc       (macOS)"
  exit 1
fi
echo "✅  g++ found: $(g++ --version | head -1)"

# ── 2. Check for Python 3 ─────────────────────────────────
if ! command -v python3 &>/dev/null; then
  echo "❌  python3 not found. Install Python 3 to run the CGI server."
  exit 1
fi
echo "✅  python3 found"

# ── 3. Create data directory ──────────────────────────────
echo ""
echo "📁  Creating directories..."
mkdir -p "$DATA_DIR"
touch "$DATA_DIR/users.txt"
touch "$DATA_DIR/transactions.txt"
chmod 666 "$DATA_DIR/users.txt" "$DATA_DIR/transactions.txt"
echo "✅  data/ directory ready"

# ── 4. Compile each CGI file ──────────────────────────────
echo ""
echo "🔨  Compiling C++ CGI endpoints..."

SOURCES=("create_user" "add_money" "send_money" "get_users" "get_transactions")

for name in "${SOURCES[@]}"; do
  src="$CGI_DIR/${name}.cpp"
  out="$CGI_DIR/${name}.cgi"

  if [ ! -f "$src" ]; then
    echo "   ⚠️  Missing: $src"
    continue
  fi

  g++ -std=c++17 -O2 -Wall \
      -I"$PROJECT_DIR" \
      -o "$out" "$src"

  chmod +x "$out"
  echo "   ✅  ${name}.cgi compiled"
done

# ── 5. Start CGI server ───────────────────────────────────
echo ""
echo "╔══════════════════════════════════════════╗"
echo "║  🚀  Server starting on port 8080        ║"
echo "║                                          ║"
echo "║  Open: http://localhost:8080             ║"
echo "║                                          ║"
echo "║  Press Ctrl+C to stop                   ║"
echo "╚══════════════════════════════════════════╝"
echo ""

cd "$PROJECT_DIR"
python3 -m http.server --cgi 8080
