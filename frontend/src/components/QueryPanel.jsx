// QueryPanel.jsx
import React, { useState } from 'react';
import { runCommand } from '../api/chemAPI';

const QueryPanel = ({ onOutputChange }) => {
  const [command, setCommand] = useState('');
  const [output, setOutput] = useState('');

  const handleRun = async () => {
    try {
      const res = await runCommand(command);
      const out = res || 'No output';
      setOutput(out);
      if (onOutputChange) onOutputChange(out);
    } catch (error) {
      const errOut = 'Error: ' + error.message;
      setOutput(errOut);
      if (onOutputChange) onOutputChange(errOut);
    }
  };

  return (
    <div className="compiler-container">
      <div className="input-panel">
        <textarea
          value={command}
          onChange={(e) => setCommand(e.target.value)}
          placeholder="Enter ChemLang commands"
        />
        <button onClick={handleRun}>Run</button>
      </div>
      <div className="output-panel">
        <pre>{output}</pre>
      </div>
    </div>
  );
};

export default QueryPanel;