const OT_RATE = 150;
const employees = [];

function setStatus(message, success = true) {
  const status = document.getElementById("status");
  status.textContent = message;
  status.style.color = success ? "#d1fae5" : "#fecaca";
  status.style.background = success
    ? "rgba(34,197,94,.12)"
    : "rgba(248,113,113,.12)";
  status.style.border = success
    ? "1px solid rgba(34,197,94,.25)"
    : "1px solid rgba(248,113,113,.25)";
}

function computeTax(gross) {
  if (gross <= 15000) return 0;
  if (gross <= 30000) return gross * 0.05;
  if (gross <= 60000) return gross * 0.1;
  return gross * 0.2;
}

function parseValue(id) {
  const element = document.getElementById(id);
  return element ? parseFloat(element.value.trim()) : NaN;
}

function addEmployee() {
  const idValue = parseValue("id");
  const name = document.getElementById("name").value.trim();
  const pay = parseValue("pay");
  const ot = parseValue("ot");

  if (!Number.isInteger(idValue) || idValue <= 0) {
    setStatus("Please enter a valid positive employee ID.", false);
    return;
  }

  if (!name) {
    setStatus("Name cannot be empty.", false);
    return;
  }

  if (Number.isNaN(pay) || pay < 0) {
    setStatus("Basic pay must be a non-negative number.", false);
    return;
  }

  if (Number.isNaN(ot) || ot < 0) {
    setStatus("OT hours must be a non-negative number.", false);
    return;
  }

  if (employees.some((item) => item.id === idValue)) {
    setStatus("Employee ID already exists. Use a different ID.", false);
    return;
  }

  employees.push({
    id: idValue,
    name,
    pay,
    ot,
  });

  setStatus(`Employee ${name} added successfully.`);
  clearForm();
  renderEmployeeTable();
}

function clearForm() {
  document.getElementById("id").value = "";
  document.getElementById("name").value = "";
  document.getElementById("pay").value = "";
  document.getElementById("ot").value = "";
}

function updateSummary() {
  const countEl = document.getElementById("summaryCount");
  if (!countEl) return;

  const count = employees.length;
  let totalPayout = 0;
  let highestNet = 0;

  employees.forEach((employee) => {
    const gross = employee.pay + employee.ot * OT_RATE;
    const tax = computeTax(gross);
    const net = gross - tax;
    totalPayout += net;
    highestNet = Math.max(highestNet, net);
  });

  countEl.textContent = count;
  document.getElementById("summaryPayout").textContent = formatCurrency(totalPayout);
  document.getElementById("summaryHighest").textContent = formatCurrency(highestNet);
}

function getEmployee(id) {
  return employees.find((employee) => employee.id === id);
}

function updateOvertime() {
  const idValue = parseValue("id");
  const ot = parseValue("ot");

  if (!Number.isInteger(idValue) || idValue <= 0) {
    setStatus("Enter a valid positive employee ID to update OT.", false);
    return;
  }

  if (Number.isNaN(ot) || ot < 0) {
    setStatus("OT hours must be a non-negative number.", false);
    return;
  }

  const employee = getEmployee(idValue);
  if (!employee) {
    setStatus("Employee not found. Cannot update OT.", false);
    return;
  }

  employee.ot = ot;
  setStatus(`OT hours updated for ${employee.name}.`);
  renderEmployeeTable();
  hideResult();
}

function showTotalPayout() {
  const totalPayout = employees.reduce((sum, employee) => {
    const gross = employee.pay + employee.ot * OT_RATE;
    const tax = computeTax(gross);
    return sum + (gross - tax);
  }, 0);

  document.getElementById("output").innerText = `Total Monthly Payout: ${formatCurrency(totalPayout)}`;
  document.getElementById("result").style.display = "block";
  setStatus("Total payout calculated.");
}

function formatCurrency(value) {
  return value.toLocaleString("en-IN", {
    style: "currency",
    currency: "INR",
    maximumFractionDigits: 2,
  });
}

function generatePayslip() {
  const idValue = parseValue("id");
  if (!Number.isInteger(idValue)) {
    setStatus("Enter the employee ID to generate a payslip.", false);
    return;
  }

  const employee = getEmployee(idValue);
  if (!employee) {
    setStatus("Employee not found. Refresh the list or add the employee first.", false);
    hideResult();
    return;
  }

  const gross = employee.pay + employee.ot * OT_RATE;
  const tax = computeTax(gross);
  const net = gross - tax;

  document.getElementById("output").innerText = `
Employee ID : ${employee.id}
Name        : ${employee.name}
Basic Pay   : ${formatCurrency(employee.pay)}
OT Hours    : ${employee.ot}
OT Pay      : ${formatCurrency(employee.ot * OT_RATE)}
Gross Pay   : ${formatCurrency(gross)}
Tax         : ${formatCurrency(tax)}
Net Pay     : ${formatCurrency(net)}
  `.trim();

  document.getElementById("result").style.display = "block";
  setStatus(`Payslip generated for ${employee.name}.`);
}

function hideResult() {
  document.getElementById("result").style.display = "none";
}

function renderEmployeeTable() {
  const tbody = document.querySelector("#employeeTable tbody");
  tbody.innerHTML = "";

  if (employees.length === 0) {
    tbody.innerHTML =
      '<tr><td colspan="7" style="text-align:center; color:#94a3b8;">No employees added yet.</td></tr>';
    hideResult();
    updateSummary();
    return;
  }

  employees.forEach((employee) => {
    const gross = employee.pay + employee.ot * OT_RATE;
    const tax = computeTax(gross);
    const net = gross - tax;

    const row = document.createElement("tr");
    row.innerHTML = `
      <td>${employee.id}</td>
      <td>${employee.name}</td>
      <td>${formatCurrency(employee.pay)}</td>
      <td>${employee.ot}</td>
      <td>${formatCurrency(gross)}</td>
      <td>${formatCurrency(tax)}</td>
      <td>${formatCurrency(net)}</td>
    `;
    tbody.appendChild(row);
  });

  updateSummary();
}

document.addEventListener("DOMContentLoaded", () => {
  renderEmployeeTable();
  updateSummary();
});
