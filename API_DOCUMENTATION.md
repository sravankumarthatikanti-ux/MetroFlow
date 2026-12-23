# MetroFlow API Documentation

All currently implemented routes are under `/api/v1`. Responses use JSON. Error responses use `{ "error": { "code": "...", "message": "..." } }` and do not include stack traces.

## Implemented routes

### `GET /api/v1/health`

Returns process/API health. This endpoint does not indicate that a traffic simulation or external traffic feed is active.

```json
{
  "status": "ok",
  "service": "metroflow-api",
  "apiVersion": "v1"
}
```

Responses: `200 OK` for the supported request method; `405 Method Not Allowed` with `Allow: GET` for another method.

### Unknown routes

An unknown path returns `404 Not Found`:

```json
{
  "error": {
    "code": "route_not_found",
    "message": "The requested API route was not found."
  }
}
```

Vehicle, intersection, parking, emergency, analytics, simulation, and DSA routes are planned but not available yet. They must not be treated as implemented until their services, validation, persistence behavior, and tests exist.
