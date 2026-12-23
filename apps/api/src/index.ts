import { createApiServer } from './server.ts';

const rawPort = process.env.PORT ?? '3001';
const parsedPort = Number(rawPort);

if (!/^\d+$/.test(rawPort) || !Number.isInteger(parsedPort) || parsedPort < 0 || parsedPort > 65535) {
  throw new Error('PORT must be an integer between 0 and 65535.');
}

const server = createApiServer();
server.once('error', () => {
  process.stderr.write('MetroFlow API failed to start. Check that PORT is available.\n');
  process.exitCode = 1;
});
server.listen(parsedPort, '127.0.0.1', () => {
  const address = server.address();
  if (!address || typeof address === 'string') {
    process.stderr.write('MetroFlow API did not bind to a TCP port.\n');
    server.close();
    process.exitCode = 1;
    return;
  }
  process.stdout.write(`MetroFlow API listening on http://127.0.0.1:${address.port}\n`);
});

function stopServer(signal) {
  server.close((error) => {
    if (error) {
      process.stderr.write(`Failed to stop API server after ${signal}.\n`);
      process.exitCode = 1;
    }
  });
}

process.once('SIGINT', () => stopServer('SIGINT'));
process.once('SIGTERM', () => stopServer('SIGTERM'));
