# Training metrics feed

The model panel remains in demonstration mode unless a read-only JSON endpoint is configured. Set the training-metrics-endpoint meta tag in index.html to a public HTTPS endpoint that supports browser CORS. The page polls it every five seconds and does not send credentials.

Example response:

    {
      "status": "running",
      "epoch": 12,
      "maxEpoch": 80,
      "loss": 0.1842,
      "validationAccuracy": 87.4,
      "gpuUtilization": 72,
      "vramUsed": 8.1,
      "logs": ["epoch 12 completed", "checkpoint saved"]
    }

All fields except status are optional. loss and validationAccuracy are numeric; gpuUtilization is a percent; vramUsed is GB; logs is an array of recent strings. Keep this endpoint read-only and do not put secrets in the page.
