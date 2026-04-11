import React from "react";
import "./Help.css";

function Help() {
  return (
    <div className="help-container">
      <h2>ChemLang Commands Help</h2>
      <p>
        Type any of the following commands in the query panel, ending with a
        semicolon <code>;</code>:
      </p>
      <ul>
        <li>
          <strong>MASS &lt;formula&gt;;</strong> — Computes the molecular mass
          of a chemical formula.
          <br />
          Example: <code>MASS H2O;</code>
        </li>
        <li>
          <strong>BALANCE &lt;equation&gt;;</strong> — Balances a chemical
          equation. Use <code>&rarr;</code> for the reaction arrow.
          <br />
          Example: <code>BALANCE H2 + O2 &rarr; H2O;</code>
        </li>
        <li>
          <strong>FIND element WHERE &lt;element_symbol&gt;;</strong> — 
          Retrieves element information such as atomic number, group, period.
          <br />
          Example: <code>FIND element WHERE O;</code>
        </li>
      </ul>
      <p>Notes:</p>
      <ul>
        <li>
          All commands must end with a semicolon <code>;</code>.
        </li>
        <li>
          Formulas, elements, and equations are case-sensitive. Use standard
          chemical notation (H, O, Na, Cl, etc.).
        </li>
        <li>
          You can type multiple commands one after another in the query panel.
        </li>
      </ul>
    </div>
  );
}

export default Help;
