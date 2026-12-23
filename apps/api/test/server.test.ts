import assert from 'node:assert/strict';
import { after, before, describe, it } from 'node:test';
import { createApiServer } from '../src/server.ts';

describe('MetroFlow API server', () => {
  let server;
  let origin;

  before(async () => {
    server = createApiServer();
    await new Promise((resolve, reject) => {
      server.once('error', reject);
      server.listen(0, '127.0.0.1', resolve);
    });
    origin = `http://127.0.0.1:${server.address().port}`;
  });

  after(async () => {
    if (server?.listening) {
      await new Promise((resolve, reject) => server.close((error) => error ? reject(error) : resolve()));
    }
  });

  it('returns an API health response with no simulated metrics', async () => {
    const response = await fetch(`${origin}/api/v1/health`);

    assert.equal(response.status, 200);
    assert.match(response.headers.get('content-type') ?? '', /^application\/json/);
    assert.equal(response.headers.get('cache-control'), 'no-store');
    assert.deepEqual(await response.json(), {
      status: 'ok',
      service: 'metroflow-api',
      apiVersion: 'v1',
    });
  });

  it('returns a consistent 404 error for unknown routes', async () => {
    const response = await fetch(`${origin}/api/v1/unknown`);

    assert.equal(response.status, 404);
    assert.deepEqual(await response.json(), {
      error: {
        code: 'route_not_found',
        message: 'The requested API route was not found.',
      },
    });
  });

  it('returns 405 and the allowed method for a mismatched health request', async () => {
    const response = await fetch(`${origin}/api/v1/health`, { method: 'POST' });

    assert.equal(response.status, 405);
    assert.equal(response.headers.get('allow'), 'GET');
    assert.deepEqual(await response.json(), {
      error: {
        code: 'method_not_allowed',
        message: 'This route supports GET requests only.',
      },
    });
  });
});
