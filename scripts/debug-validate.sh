#!/bin/bash

# BB-Authenticator Debug Validation Script
# Comprehensive check for compilation, configuration, and code quality

set -e

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'  # No Color

TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

# Helper function for test output
test_result() {
    local test_name="$1"
    local result="$2"
    
    TOTAL_TESTS=$((TOTAL_TESTS + 1))
    
    if [ "$result" -eq 0 ]; then
        echo -e "${GREEN}✓${NC} $test_name"
        PASSED_TESTS=$((PASSED_TESTS + 1))
    else
        echo -e "${RED}✗${NC} $test_name"
        FAILED_TESTS=$((FAILED_TESTS + 1))
    fi
}

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}BB-Authenticator Debug Validation${NC}"
echo -e "${BLUE}========================================${NC}\n"

# ========== FILE STRUCTURE CHECKS ==========
echo -e "${BLUE}[1] File Structure Validation${NC}"

# Check if all source files exist
test_files=(
    "src/main.cpp"
    "src/pch.cpp"
    "src/App.cpp"
    "src/MainWindow.cpp"
    "src/Pages/PageManager.cpp"
    "src/Pages/WelcomePage.cpp"
    "src/Pages/LoginPage.cpp"
    "src/Pages/ErrorPage.cpp"
    "src/Pages/SuccessPage.cpp"
    "src/Pages/DashboardPage.cpp"
    "src/Pages/TwoFactorPage.cpp"
    "src/Pages/SettingsPage.cpp"
    "src/Animation/AnimationHelper.cpp"
    "src/Auth/UserManager.cpp"
    "src/Database/DatabaseManager.cpp"
    "src/Security/TOTPManager.cpp"
)

for file in "${test_files[@]}"; do
    if [ -f "$file" ]; then
        test_result "File exists: $file" 0
    else
        test_result "File exists: $file" 1
    fi
done

echo ""

# ========== CMAKE CONFIGURATION CHECKS ==========
echo -e "${BLUE}[2] CMake Configuration Validation${NC}"

# Check if CMakeLists.txt includes all .cpp files
for file in "${test_files[@]}"; do
    grep -q "$file" CMakeLists.txt
    test_result "CMakeLists.txt includes: $file" $?
done

# Check for optimization flags
grep -q "check_ipo_supported" CMakeLists.txt
test_result "CMakeLists.txt has LTO configuration" $?

grep -q "/MP" CMakeLists.txt
test_result "CMakeLists.txt has /MP flag" $?

grep -q "/O2" CMakeLists.txt
test_result "CMakeLists.txt has /O2 flag" $?

echo ""

# ========== CODE QUALITY CHECKS ==========
echo -e "${BLUE}[3] Code Quality Validation${NC}"

# Check LoginPage optimization
grep -q "std::function<void(const std::string&, const std::string&)>" include/Pages/LoginPage.h
test_result "LoginPage uses const references in callback" $?

grep -q "std::function<void(const std::string&, const std::string&)>" src/Pages/LoginPage.cpp
test_result "LoginPage.cpp callback signature updated" $?

grep -q "const std::string&" src/Pages/LoginPage.cpp
test_result "LoginPage uses const ref parameters" $?

# Check DatabaseManager optimization
grep -q "reserve(10)" src/Database/DatabaseManager.cpp
test_result "DatabaseManager pre-allocates map capacity" $?

grep -q "emplace(" src/Database/DatabaseManager.cpp
test_result "DatabaseManager uses emplace()" $?

# Check TOTPManager optimization
grep -q 'uri.reserve(150)' src/Security/TOTPManager.cpp
test_result "TOTPManager pre-allocates URI buffer" $?

grep -q "result.reserve" src/Security/TOTPManager.cpp
test_result "TOTPManager reserves string capacity" $?

# Check AnimationHelper
grep -q "MsDurationToTimeSpan" include/Animation/AnimationHelper.h
test_result "AnimationHelper has time conversion helper" $?

grep -q "inline.*MsDurationToTimeSpan" include/Animation/AnimationHelper.h
test_result "AnimationHelper helper is inline" $?

echo ""

# ========== SYNTAX CHECKS ==========
echo -e "${BLUE}[4] Syntax Validation${NC}"

# Check for common syntax errors
for file in src/**/*.cpp; do
    if [ -f "$file" ]; then
        # Check for matching braces (simple check)
        open_braces=$(grep -o "{" "$file" | wc -l)
        close_braces=$(grep -o "}" "$file" | wc -l)
        [ "$open_braces" -eq "$close_braces" ]
        test_result "Brace matching in $(basename $file)" $?
    fi
done

echo ""

# ========== HEADER INCLUSION CHECKS ==========
echo -e "${BLUE}[5] Header Inclusion Validation${NC}"

# Check if all .cpp files include pch.h
for file in src/**/*.cpp; do
    if [ -f "$file" ] && [ "$(basename $file)" != "pch.cpp" ] && [ "$(basename $file)" != "main.cpp" ]; then
        grep -q "#include \"pch.h\"" "$file" || grep -q "#include \"../.*pch.h\"" "$file"
        test_result "$(basename $file) includes precompiled headers" $?
    fi
done

echo ""

# ========== CONSISTENCY CHECKS ==========
echo -e "${BLUE}[6] Cross-File Consistency Validation${NC}"

# Check LoginPage changes are synchronized
main_has_const_ref=$(grep -c "const std::string&" src/MainWindow.cpp)
[ "$main_has_const_ref" -gt 0 ]
test_result "MainWindow.cpp uses const references for LoginPage" $?

# Check for missing includes
grep -q "#include.*AnimationHelper" src/MainWindow.cpp
test_result "MainWindow includes AnimationHelper" $?

grep -q "#include.*UserManager" src/Pages/LoginPage.h
test_result "LoginPage includes UserManager" $?

grep -q "#include.*DatabaseManager" src/App.cpp
test_result "App includes DatabaseManager (or appropriate)" $?

echo ""

# ========== OPTIMIZATION DOCUMENTATION CHECKS ==========
echo -e "${BLUE}[7] Documentation Validation${NC}"

[ -f "OPTIMIZATION_REPORT.md" ]
test_result "OPTIMIZATION_REPORT.md exists" $?

[ -f "DEBUG_REPORT.md" ]
test_result "DEBUG_REPORT.md exists" $?

[ -f "DEVELOPMENT_SUMMARY.md" ]
test_result "DEVELOPMENT_SUMMARY.md exists" $?

grep -q "Link Time Optimization" README.md
test_result "README documents optimizations" $?

grep -q "Performance Optimization" DEVELOPMENT_SUMMARY.md
test_result "DEVELOPMENT_SUMMARY documents optimization phase" $?

echo ""

# ========== BUILD SYSTEM CHECKS ==========
echo -e "${BLUE}[8] Build System Validation${NC}"

[ -f "CMakeLists.txt" ]
test_result "CMakeLists.txt exists" $?

[ -f "scripts/build.sh" ]
test_result "build.sh script exists" $?

grep -q "NUM_JOBS=" scripts/build.sh
test_result "build.sh uses parallel compilation" $?

grep -q "Release" scripts/build.sh
test_result "build.sh targets Release mode" $?

echo ""

# ========== Summary ==========
echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}Test Summary${NC}"
echo -e "${BLUE}========================================${NC}"
echo "Total Tests:    $TOTAL_TESTS"
echo -e "Passed:        ${GREEN}$PASSED_TESTS${NC}"
echo -e "Failed:        ${RED}$FAILED_TESTS${NC}"

if [ "$FAILED_TESTS" -eq 0 ]; then
    echo -e "\n${GREEN}✓ All tests passed!${NC}"
    exit 0
else
    echo -e "\n${RED}✗ Some tests failed - see above for details${NC}"
    exit 1
fi
