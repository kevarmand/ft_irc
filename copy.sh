find tests -type f \( -name "*" -o -name "*.hpp" \) | sort | while read f; do
    echo "===== FILE: $f ====="
    cat "$f"
    echo
done
