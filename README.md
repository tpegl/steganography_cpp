# C++ Steganography

This project contains all the base C++ code that makes up another application. There is a NodeJS web application
that utilises the Node library built by this project

> This Project has also somewhat been superceded by a Rust version which is currently only for image files but will eventually support all the file formats this one does

### What is this repository for?

* Provides methods for steganography encoding and decoding across multiple file formats, as of v0.0.1 this is JPEG, PNG, PSD and PDF.

### How do I get set up?

* There is a Dockerfile that, when run, will generate the NodeJS Addon and store it in the `/app/steganography/build/Release` directory as
  a `steganography.node` file. This is then referenced in the `index.js` file and exported for use in another Node 
  project.
* You can also just use `npm run build` to get the built `steganography.node` module.

### Dependencies
* There are some external dependencies. `libjpeg` and `libpng`. `png++` and `jpeg++` are dependencies but are included in the `deps`
  directory.

### Testing: TODO

### Deployment
* To deploy, use as part of a further NodeJS application. This can be achieved using Docker or using the `npm run build` command and install in your Node app.
  
### How to use 

**_These are only examples. You should alter them to better suit your apps needs_**

From a Node app:


``` JS
import { steganography } from 'steganography';
const encoded: string = steganography.encode( input_filepath, text_to_encode, output_filpath );
const decoded: string = steganography.decode( input_filepath );
```

From a Node Docker container using the provided Dockerfile as a builder:

#### Build this container
`docker build . -t stegano_cpp`

#### Node app container
```dockerfile
FROM stegano_cpp as builder

WORKDIR /app
USER node

COPY --chown=node:node package*.json ./
RUN npm install
```

---
Please feel free to fork, raise issues or even offer suggestions for things you'd want from this. It's still very early in development 
and there are so many file formats I would like to include. Supporting all of them is a little tricky, especially JPEG files due to their 
annoying (but neat) structure.
