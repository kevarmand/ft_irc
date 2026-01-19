find src -type f \( -name "*.cpp" -o -name "*.hpp" \) | sort | while read f; do
    echo "===== FILE: $f ====="
    cat "$f"
    echo
done
