find src/tools -type f \( -name "log*" -o -name "*.hpp" \) | sort | while read f; do
    echo "===== FILE: $f ====="
    cat "$f"
    echo
done