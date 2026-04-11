<<<<<<< HEAD
# ChemLang 🧪

A domain-specific language (DSL) for chemistry with a modern web interface. ChemLang simplifies chemistry calculations and equations by providing an intuitive set of commands for molecular mass computation, equation balancing, and element information retrieval.

## Features ✨

- **Molecular Mass Calculation** - Compute accurate molecular masses for chemical compounds
- **Equation Balancing** - Automatically balance chemical equations with proper coefficients
- **Element Lookup** - Query the periodic table for element properties and information
- **Web Interface** - Modern React web application for easy interaction
- **REST API** - Express.js backend API for programmatic access
- **Production Parser** - Compiled C lexer/parser built with flex and bison
- **Periodic Table Data** - Complete periodic table with atomic properties

## Project Architecture

```
ChemLang/
├── backend/              # C compiler & parser (flex/bison)
│   ├── lexer.l           # Lexical analyzer definition
│   ├── parser.y          # Parser grammar definition
│   ├── chem_utils.c/h    # Chemistry algorithms
│   ├── cJSON.c/h         # JSON parsing library
│   └── build/
│       ├── chemlang.exe  # Compiled executable
│       └── data/
│           └── elements.json  # Periodic table data
├── backend-api/          # Express.js REST API
│   └── server.js         # API server
├── frontend/             # React web application
│   ├── src/
│   │   ├── App.jsx       # Main app component
│   │   └── components/   # UI components
│   └── vite.config.js    # Vite configuration
└── tests/                # Test cases and validation
```

## Quick Start 🚀

### Prerequisites

- Node.js 16+ (for frontend and backend-api)
- npm or yarn package manager
- C compiler (for rebuilding backend, if needed)

### Installation & Running

**Step 1: Backend API Setup**

```bash
cd backend-api
npm install
npm start
```

Backend API will run on `http://localhost:3000`

**Step 2: Frontend Setup** (in a new terminal)

```bash
cd frontend
npm install
npm run dev
```

Frontend will open at `http://localhost:5173`

**Step 3: Access the Application**
Open your browser and navigate to the URL provided by the frontend (usually `http://localhost:5173`)

## Usage Examples 📝

### Molecular Mass Calculation

```
MASS H2O;           # Water: 18.015 u
MASS CO2;           # Carbon dioxide: 44.009 u
MASS (NH4)2SO4;     # Ammonium sulfate: 132.14 u
MASS K4[Fe(CN)6];   # Complex ions supported
```

### Equation Balancing

```
BALANCE H2 + O2 -> H2O;
BALANCE C3H8 + O2 -> CO2 + H2O;
BALANCE Al2(SO4)3 + Ca(OH)2 -> Al(OH)3 + CaSO4;
```

### Element Information

```
FIND element WHERE H;   # Hydrogen properties
FIND element WHERE Fe;  # Iron properties
FIND element WHERE Cl;  # Chlorine properties
```

## API Reference 🔌

### POST /run

Execute a ChemLang command via API

**Request:**

```json
{
  "command": "MASS H2O;"
}
```

**Response:**

```json
{
  "output": "Molecular mass of H2O: 18.015 u"
}
```

## Current Test Coverage ✅

- **MASS Command**: 9 test cases (Easy/Medium/Hard)
- **BALANCE Command**: 9 test cases (Easy/Medium/Hard)
- **FIND ELEMENT WHERE**: 6+ test cases (Easy/Medium/Hard)

See [tests/test_commands.json](tests/test_commands.json) for complete test suite.

## Building the Backend (Optional) 🔧

If you need to rebuild the C backend:

```bash
cd backend
# On Windows, use flex and bison (or win_flex/win_bison)
flex lexer.l
bison -d parser.y
gcc lex.yy.c parser.tab.c main.c chem_utils.c cJSON.c -o build/chemlang.exe -lm
```

The pre-compiled `chemlang.exe` is already included, so this is only necessary if modifying the lexer/parser.

## Project Components 🏗️

### Backend (C)

- **Lexer** ([lexer.l](backend/lexer.l)): Tokenizes ChemLang commands
- **Parser** ([parser.y](backend/parser.y)): Parses and validates syntax
- **Chemistry Engine** ([chem_utils.c](backend/chem_utils.c)): Implements:
  - Molecular mass calculation
  - Chemical equation balancing using linear algebra
  - Element database query
- **Data** ([elements.json](backend/build/data/elements.json)): Complete periodic table

### Backend API (Node.js/Express)

- Receives ChemLang commands via REST API
- Executes commands using the compiled `chemlang.exe`
- Handles cross-origin requests with CORS
- Input sanitization for security

### Frontend (React/Vite)

- Query panel for user input
- Display results with formatting
- Periodic table visualization
- Help documentation

## Dependencies 📦

### Backend API

- `express` - Web framework
- `cors` - Cross-origin resource sharing

### Frontend

- `react` - UI library
- `react-dom` - React DOM rendering
- `vite` - Build tool

## File Structure Details 📂

```
backend/
  ├── chem_utils.c/h        # Core chemistry algorithms
  ├── lexer.l               # Flex lexical rules
  ├── parser.y              # Bison grammar rules
  ├── main.c                # C entry point
  ├── cJSON.c/h             # JSON library
  └── build/
      └── chemlang.exe      # Compiled binary

backend-api/
  ├── server.js             # Express server
  ├── package.json
  └── temp/                 # Temporary files for processing

frontend/
  ├── src/
  │   ├── App.jsx           # Main component
  │   ├── main.jsx          # React entry
  │   ├── api/
  │   │   └── chemAPI.js    # API client
  │   └── components/
  │       ├── QueryPanel.jsx
  │       ├── PeriodicTable.jsx
  │       └── Help.jsx
  ├── index.html
  ├── package.json
  └── vite.config.js
```

## Supported Chemistry Operations 🧬

### Compound Parsing

- Simple formulas: `H2O`, `CO2`, `NaCl`
- Hydrated compounds: `CuSO4·5H2O`
- Parentheses: `Ca(OH)2`, `(NH4)2SO4`
- Complex brackets: `K4[Fe(CN)6]`

### Equation Balancing

- Simple reactions
- Complex multi-product/reactant equations
- Integers and fractional coefficients support

## Testing 🧪

Run the test suite:

```bash
cd tests
.\run_tests.bat          # Windows
# or reference test_commands.json for manual testing
```

Test cases include easy, medium, and hard difficulty levels covering all core features.

## License 📄

MIT License - Feel free to use and modify as needed.

## Contributing 🤝

Contributions are welcome! Please feel free to submit issues, fork the repository, and create pull requests for any improvements.

## Project Status 📊

This is a **production-ready project** suitable for:

- Chemistry education and learning
- Automated chemistry calculations
- Academic research support
- Chemical equation verification

## Troubleshooting 🔍

**Backend not responding?**

- Ensure `backend/build/chemlang.exe` exists
- Check that `backend/build/data/elements.json` is present
- Verify backend API is running on the correct port

**Frontend shows errors?**

- Clear browser cache and reload
- Ensure both backend API and frontend servers are running
- Check network tab in browser DevTools

**Invalid command error?**

- Verify command syntax matches examples
- Check element symbols are valid (capitalization matters)
- Ensure commands end with semicolon `;`

## Author 👨‍💻

ChemLang - A modern chemistry DSL for the web

---

**Enjoy using ChemLang! 🎉**
=======
# ChemLang
Chemical Language Compiler
>>>>>>> 3b1fe0ec44a359f34a7ae133c14708839e45cf25
