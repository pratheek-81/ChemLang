export async function runCommand(command) {
  const res = await fetch('http://localhost:5000/run', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ command })
  });
  // return await res.text();
  const data = await res.json();
  
  // Extract output and handle newlines properly
  if (data.output) {
    return data.output.replace(/\\r\\n/g, '\n').replace(/\\n/g, '\n').replace(/\\r/g, '\n');
  }
  
  if (data.error) {
    throw new Error(data.error);
  }
  
  return 'No output';
}
