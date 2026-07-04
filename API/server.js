import express from 'express'

const app = express()

app.get('/usuarios', (req, res) => {
    req.send('show papai')
})

app.listen(3000)