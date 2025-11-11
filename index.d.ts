declare namespace steganography {
  export function encode( file: string, text: string, output: string, ratio: number ): string;
  export function decode( file: string ): string;
}

export default steganography;