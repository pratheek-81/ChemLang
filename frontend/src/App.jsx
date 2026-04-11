import React, { useState } from "react";
import "./App.css";
import QueryPanel from "./components/QueryPanel";
import PeriodicTable from "./components/PeriodicTable";
import Help from "./components/Help";
function App() {
  const [activeView, setActiveView] = useState("query"); // default view

  return (
    <div className="app-container">
      {activeView === "periodic" ? (
        <>
          {/* Top bar for Periodic Table view */}
          <div className="top-bar">
            <h1>ChemLang Web Interface</h1>
            <div className="button-group">
              <button onClick={() => setActiveView("periodic")}>
                Periodic Table
              </button>
              <button onClick={() => setActiveView("balance")}>
                Balance Reaction/Molecular Mass
              </button>
              <button onClick={() => setActiveView("help")}>Help</button>
            </div>
          </div>
          {/* Main content */}
          <div className="main-content">
            <PeriodicTable />
          </div>
        </>
      ) : (
        <>
          {/* Sidebar for other views */}
          <div className="sidebar">
            <h1>ChemLang Web Interface</h1>
            <div className="button-group">
              <button onClick={() => setActiveView("periodic")}>
                Periodic Table
              </button>
              <button onClick={() => setActiveView("balance")}>
                Balance Reaction/Molecular Mass
              </button>
              <button onClick={() => setActiveView("help")}>Help</button>
            </div>
          </div>
          {/* Main content */}
          {(activeView === "query" || activeView === "balance") && (
            <QueryPanel />
          )}
          {activeView === "help" && <Help />}
        </>
      )}
    </div>
  );
}

export default App;