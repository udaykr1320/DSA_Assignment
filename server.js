const express = require("express");
const path = require("path");
const { spawn } = require("child_process");

const app = express();
const PORT = process.env.PORT || 3000;
const executable = path.join(__dirname, process.platform === "win32" ? "stackcalc.exe" : "stackcalc");

app.use(express.json({ limit: "2kb" }));

app.get("/", (request, response) => response.sendFile(path.join(__dirname, "index.html")));
app.get("/style.css", (request, response) => response.sendFile(path.join(__dirname, "style.css")));
app.get("/script.js", (request, response) => response.sendFile(path.join(__dirname, "script.js")));

app.post("/calculate", (request, response) => {
  const expression = request.body && request.body.expression;
  if (typeof expression !== "string" || expression.trim().length === 0) {
    return response.status(400).json({ error: "Enter an expression to calculate." });
  }
  if (expression.length > 1024) {
    return response.status(400).json({ error: "Expression is too long (maximum 1024 characters)." });
  }

  const child = spawn(executable, [expression], { shell: false, windowsHide: true });
  let output = "";
  let errorOutput = "";
  child.stdout.setEncoding("utf8");
  child.stderr.setEncoding("utf8");
  child.stdout.on("data", (chunk) => { output += chunk; });
  child.stderr.on("data", (chunk) => { errorOutput += chunk; });
  child.on("error", (error) => {
    console.error("Could not start StackCalc:", error.message);
    if (!response.headersSent) {
      response.status(500).json({ error: "Calculator could not start. Compile main.c with npm run build." });
    }
  });
  child.on("close", (code) => {
    if (response.headersSent) return;
    if (code !== 0) {
      return response.status(400).json({ error: errorOutput.trim() || "The expression could not be calculated." });
    }
    try {
      response.json(JSON.parse(output));
    } catch (error) {
      console.error("Calculator returned invalid output:", error.message);
      response.status(500).json({ error: "Calculator returned an invalid response." });
    }
  });
});

app.listen(PORT, () => {
  console.log(`StackCalc is running at http://localhost:${PORT}`);
});
