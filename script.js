const form = document.getElementById("calculator-form");
const expressionInput = document.getElementById("expression");
const answerOutput = document.getElementById("answer");
const infixOutput = document.getElementById("infix-output");
const postfixOutput = document.getElementById("postfix-output");
const stepsContainer = document.getElementById("stack-steps");
const stepCount = document.getElementById("step-count");
const errorMessage = document.getElementById("error-message");

function clearResult() {
  answerOutput.textContent = "—";
  infixOutput.textContent = "Waiting for input";
  postfixOutput.textContent = "—";
  stepsContainer.replaceChildren();
  const empty = document.createElement("p");
  empty.className = "empty-state";
  empty.textContent = "Your postfix evaluation steps will appear here.";
  stepsContainer.append(empty);
  stepCount.textContent = "0 steps";
  errorMessage.hidden = true;
  errorMessage.textContent = "";
}

function renderSteps(steps) {
  stepsContainer.replaceChildren();
  steps.forEach((step, index) => {
    const row = document.createElement("div");
    row.className = "step";

    const token = document.createElement("span");
    token.className = "step-token";
    token.textContent = `${String(index + 1).padStart(2, "0")} · ${step.token}`;

    const operation = document.createElement("span");
    operation.className = "step-operation";
    operation.textContent = step.operation;

    const stack = document.createElement("span");
    stack.className = "step-stack";
    stack.textContent = step.stack.length ? `[ ${step.stack.join(", ")} ]` : "[ empty ]";

    row.append(token, operation, stack);
    stepsContainer.append(row);
  });
  stepCount.textContent = `${steps.length} ${steps.length === 1 ? "step" : "steps"}`;
}

form.addEventListener("submit", async (event) => {
  event.preventDefault();
  const expression = expressionInput.value.trim();
  if (!expression) {
    errorMessage.textContent = "Enter an expression to calculate.";
    errorMessage.hidden = false;
    expressionInput.focus();
    return;
  }

  errorMessage.hidden = true;
  const calculateButton = form.querySelector('[type="submit"]');
  calculateButton.disabled = true;
  calculateButton.textContent = "Calculating…";
  try {
    const response = await fetch("/calculate", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ expression })
    });
    const data = await response.json();
    if (!response.ok) throw new Error(data.error || "Calculation failed.");

    infixOutput.textContent = expression;
    postfixOutput.textContent = data.postfix;
    answerOutput.textContent = String(data.result);
    renderSteps(data.steps);
  } catch (error) {
    errorMessage.textContent = error.message || "Could not connect to the calculator.";
    errorMessage.hidden = false;
  } finally {
    calculateButton.disabled = false;
    calculateButton.innerHTML = 'Calculate <span aria-hidden="true">→</span>';
  }
});

document.querySelectorAll(".key[data-value]").forEach((button) => {
  button.addEventListener("click", () => {
    const start = expressionInput.selectionStart;
    const end = expressionInput.selectionEnd;
    const value = button.dataset.value;
    expressionInput.setRangeText(value, start, end, "end");
    expressionInput.focus();
  });
});

document.querySelectorAll('[data-action="clear"], #clear-button').forEach((button) => {
  button.addEventListener("click", () => {
    expressionInput.value = "";
    clearResult();
    expressionInput.focus();
  });
});

document.querySelector('[data-action="backspace"]').addEventListener("click", () => {
  const start = expressionInput.selectionStart;
  const end = expressionInput.selectionEnd;
  if (start === end && start > 0) {
    expressionInput.setRangeText("", start - 1, end, "end");
  } else if (start !== end) {
    expressionInput.setRangeText("", start, end, "end");
  }
  expressionInput.focus();
});

clearResult();
