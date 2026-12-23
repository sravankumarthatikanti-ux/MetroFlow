import { createServer } from 'node:http';

const API_VERSION = 'v1';

function sendJson(response, statusCode, body) {
  response.writeHead(statusCode, {
    'content-type': 'application/json; charset=utf-8',
    'cache-control': 'no-store',
    'x-content-type-options': 'nosniff',
  });
  response.end(JSON.stringify(body));
}

export function createApiServer() {
  return createServer((request, response) => {
    const requestUrl = new URL(request.url ?? '/', 'http://localhost');

    if (requestUrl.pathname === `/api/${API_VERSION}/health`) {
      if (request.method !== 'GET') {
        response.setHeader('allow', 'GET');
        sendJson(response, 405, {
          error: {
            code: 'method_not_allowed',
            message: 'This route supports GET requests only.',
          },
        });
        return;
      }

      sendJson(response, 200, {
        status: 'ok',
        service: 'metroflow-api',
        apiVersion: API_VERSION,
      });
      return;
    }

    sendJson(response, 404, {
      error: {
        code: 'route_not_found',
        message: 'The requested API route was not found.',
      },
    });
  });
}
