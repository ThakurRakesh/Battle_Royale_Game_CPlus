#!/bin/bash
# ================================================================
# Skyfire: Zerodrop — Android Release Keystore Generator (Linux/macOS)
# ================================================================
# Run this ONCE to create the release signing key.
# BACKUP THE RESULTING .jks FILE SECURELY (offline + cloud)!
# LOSING IT MEANS PERMANENT INABILITY TO UPDATE ON GOOGLE PLAY.
# ================================================================

set -euo pipefail

KEYSTORE_PATH="skyfire-release.jks"
ALIAS="skyfire"
VALIDITY=9125  # 25 years
KEY_ALG="RSA"
KEY_SIZE=2048
SIG_ALG="SHA256withRSA"

echo "========================================================"
echo "  Skyfire: Zerodrop — Release Keystore Generator"
echo "  This creates the signing key for Google Play uploads."
echo "========================================================"
echo

if [[ -f "$KEYSTORE_PATH" ]]; then
    echo "[WARN] Keystore already exists: $KEYSTORE_PATH"
    read -p "Do you want to overwrite? (y/N): " -n 1 -r
    echo
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        echo "Aborted."
        exit 1
    fi
fi

echo
read -s -p "Enter keystore password (storepass): " STOREPASS
echo
if [[ -z "$STOREPASS" ]]; then
    echo "Password cannot be empty."
    exit 1
fi

echo
read -s -p "Enter key password (keypass) [same as storepass]: " KEYPASS
echo
if [[ -z "$KEYPASS" ]]; then
    KEYPASS="$STOREPASS"
fi

echo
echo "Distinguished Name (DN) details:"
echo "CN=Skyfire Studios, OU=Skyfire: Zerodrop, O=Skyfire Studios, L=City, ST=State, C=US"
echo "(Press Enter to accept defaults, or type custom values)"

read -p "CN [Skyfire Studios]: " DN_CN
read -p "OU [Skyfire: Zerodrop]: " DN_OU
read -p "O [Skyfire Studios]: " DN_O
read -p "L [City]: " DN_L
read -p "ST [State]: " DN_ST
read -p "C [US]: " DN_C

DN_CN="${DN_CN:-Skyfire Studios}"
DN_OU="${DN_OU:-Skyfire: Zerodrop}"
DN_O="${DN_O:-Skyfire Studios}"
DN_L="${DN_L:-City}"
DN_ST="${DN_ST:-State}"
DN_C="${DN_C:-US}"

DN="CN=$DN_CN, OU=$DN_OU, O=$DN_O, L=$DN_L, ST=$DN_ST, C=$DN_C"

echo
echo "Generating keystore..."
echo "  keystore: $KEYSTORE_PATH"
echo "  alias:    $ALIAS"
echo "  validity: $VALIDITY days"
echo "  DN:       $DN"
echo

keytool -genkeypair \
    -alias "$ALIAS" \
    -keyalg "$KEY_ALG" \
    -keysize "$KEY_SIZE" \
    -sigalg "$SIG_ALG" \
    -keystore "$KEYSTORE_PATH" \
    -storepass "$STOREPASS" \
    -keypass "$KEYPASS" \
    -dname "$DN" \
    -validity "$VALIDITY" \
    -storetype JKS

if [[ $? -ne 0 ]]; then
    echo "[ERROR] keytool failed. Check Java JDK installation and PATH."
    exit 1
fi

echo
echo "========================================================"
echo "[SUCCESS] Keystore created: $KEYSTORE_PATH"
echo
echo "╔══════════════════════════════════════════════════════════════╗"
echo "║  CRITICAL: BACKUP THIS FILE NOW!                            ║"
echo "║                                                             ║"
echo "║  1. Copy $KEYSTORE_PATH to:                                ║"
echo "║     - Encrypted USB drive (offline)                        ║"
echo "║     - Encrypted cloud storage (e.g., 1Password, Bitwarden) ║"
echo "║     - Print QR code of password + store in safe            ║"
echo "║                                                             ║"
echo "║  2. Record these credentials securely:                     ║"
echo "║     Keystore password: $STOREPASS                           ║"
echo "║     Key password:      $KEYPASS                             ║"
echo "║     Alias:               $ALIAS                             ║"
echo "║                                                             ║"
echo "║  3. Add to Git secrets for CI/CD (NEVER commit .jks)       ║"
echo "║                                                             ║"
echo "║  LOSING THIS FILE = PERMANENT LOSS OF PLAY STORE UPDATES   ║"
echo "╚═════════════════════════════════════════════════════════════╝"
echo

echo "Verification:"
keytool -list -v -keystore "$KEYSTORE_PATH" -storepass "$STOREPASS" -alias "$ALIAS"

echo
echo "Done."