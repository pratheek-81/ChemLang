const express = require("express");
const { exec } = require("child_process");
const cors = require("cors");
const fs = require("fs");
const path = require("path");
const os = require("os");

const app = express();
app.use(cors());
app.use(express.json());

// Determine platform-specific executable name
const EXECUTABLE_NAME = os.platform() === "win32" ? "chemlang.exe" : "chemlang";

// Path to the ChemLang executable
const CHEMLANG_PATH = path.join(__dirname, "..", "backend", "build", EXECUTABLE_NAME);

// Path to the temp directory for input files
const TEMP_DIR = path.join(__dirname, "temp");
if (!fs.existsSync(TEMP_DIR)) {
  fs.mkdirSync(TEMP_DIR, { recursive: true });
}

// Path to data directory
const DATA_DIR = path.join(__dirname, "..", "backend", "build", "data");
if (!fs.existsSync(DATA_DIR)) {
  console.warn(`Warning: Data directory ${DATA_DIR} does not exist. Ensure elements.json is present.`);
}

// Validate executable existence
if (!fs.existsSync(CHEMLANG_PATH)) {
  console.error(`Error: ChemLang executable not found at ${CHEMLANG_PATH}`);
  process.exit(1);
}

// Basic input sanitization
const sanitizeCommand = (command) => {
  // Allow only alphanumeric, parentheses, brackets, +, ;, ->, and whitespace
  const validPattern = /^[A-Za-z0-9\(\)\[\]\+\-\>\;\s]+$/;
  return validPattern.test(command) ? command : null;
};

// POST endpoint to run ChemLang
app.post("/run", (req, res) => {
  const { command } = req.body;

  if (!command || command.trim() === "") {
    return res.status(400).json({ error: "No command provided" });
  }

  // Sanitize input
  const sanitizedCommand = sanitizeCommand(command);
  if (!sanitizedCommand) {
    return res.status(400).json({ error: "Invalid command: contains disallowed characters" });
  }

  // Generate unique temp filename
  const tempFileName = `temp_${Date.now()}.chem`;
  const tempFilePath = path.join(TEMP_DIR, tempFileName);

  // Write command to temp file
  try {
    fs.writeFileSync(tempFilePath, sanitizedCommand, { encoding: "utf8" });
  } catch (writeErr) {
    console.error("Error writing temp file:", writeErr);
    return res.status(500).json({ error: "Failed to write temporary file" });
  }

  // Execute ChemLang
  const execCmd = `${JSON.stringify(CHEMLANG_PATH)} ${JSON.stringify(tempFilePath)}`;
  exec(execCmd, { cwd: path.dirname(CHEMLANG_PATH) }, (err, stdout, stderr) => {
    
    // Cleanup temp file
    fs.unlink(tempFilePath, (unlinkErr) => {
      if (unlinkErr) console.warn(`Failed to delete temp file ${tempFilePath}:`, unlinkErr);
    });

    if (err || stderr) {
      console.error("Execution error:", err || stderr);
      return res.status(500).json({ error: stderr || err?.message || "Unknown execution error" });
    }

    // ✅ Add spacing to separate multiple outputs
    const formattedOut = stdout.trim() + "\n\n";

    res.json({ output: formattedOut });
  });
});

// Basic health check route
app.get("/", (req, res) => {
  res.send("🚀 ChemLang Backend API is running");
});

// Start server
const PORT = process.env.PORT || 5000;
app.listen(PORT, () => {
  console.log(`✅ Server running at http://localhost:${PORT}`);
});